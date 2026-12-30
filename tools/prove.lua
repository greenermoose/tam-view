#!/usr/bin/env lua5.5
-- prove.lua: break the viewer once per entry of tests/keys.lua, and check that
-- the entry's test notices.
--
-- Usage: make prove [ONLY=<id>]
--
-- Works in a temporary folder; src/ is only read. For each entry it applies
-- the break, compiles that one file, links a viewer and checks three things:
--   1. the broken viewer still starts, shows a file and quits (test "smoke"),
--      so a break that ruins everything proves nothing;
--   2. the entry's test fails on the broken viewer;
--   3. the same test passes on the real viewer.
-- An entry without a test gets only the first check and counts as "todo".
-- Entries run side by side, one per CPU.

local BUILD = os.getenv("BUILD") or "build"
local CC = os.getenv("CC") or "cc"
local VERSION = os.getenv("VERSION") or ""
local LUA = os.getenv("LUA") or "lua5.5"
local FLAGS = (os.getenv("CPPFLAGS") or "") .. " -DWATCH_INTERVAL_MS=60 -std=c17 -O0 -w"

local function quote(s) return "'" .. s:gsub("'", "'\\''") .. "'" end

-- Run a shell command. Returns its exit status and all it printed.
local function run(command)
    local pipe = assert(io.popen("{ " .. command .. "\n} 2>&1; echo \"=$?\""))
    local text = pipe:read("a")
    pipe:close()
    local output, status = text:match("^(.*)=(%d+)\n$")
    return tonumber(status), output
end

local function read(path)
    local file = assert(io.open(path, "rb"))
    local text = file:read("a")
    file:close()
    return text
end

local function version_flag() return " -DVIEW_VERSION=" .. quote('"' .. VERSION .. '"') .. " " end

local function compile(source, object)
    return run(CC .. " " .. FLAGS .. version_flag() .. "-c -o " .. quote(object) .. " " .. quote(source))
end

-- The shell command that runs an entry's test on a viewer.
local function test_command(name, viewer)
    if name == "test-pty" then return "timeout 60 " .. BUILD .. "/test-pty " .. quote(viewer) end
    if name == "cli" then
        return "LUA=" .. quote(LUA) .. " timeout 60 sh tests/cli.sh " .. quote(viewer) .. " " .. quote(VERSION)
    end
    return "timeout 60 " .. BUILD .. "/test-keys " .. quote(viewer) .. " " .. quote(name)
end

local function count_of(text, find)
    local count, at = 0, 1
    while true do
        local first, last = text:find(find, at, true)
        if not first then return count end
        count, at = count + 1, last + 1
    end
end

-- Prove one entry. Returns "ok", "todo" or "BAD" and a reason.
local function prove(entry, work)
    local file = entry.file or "src/core.c"
    local source = read(file)
    if not entry.file and count_of(source, entry.find) == 0 then
        file = "src/pager.c"
        source = read(file)
    end
    local count = count_of(source, entry.find)
    if count ~= 1 then
        return "BAD", ("its \"find\" text is in %s %d times, not once"):format(file, count)
    end
    local first, last = source:find(entry.find, 1, true)
    local base = work .. "/" .. entry.id
    local out = assert(io.open(base .. ".c", "wb"))
    out:write(source:sub(1, first - 1), entry.replace, source:sub(last + 1))
    out:close()
    local status, text = compile(base .. ".c", base .. ".o")
    if status ~= 0 then return "BAD", "the break does not compile:\n" .. text end

    local objects = {}
    for _, name in ipairs({ "main", "watch", "core", "pager", "window", "interface", "doc" }) do
        objects[#objects + 1] = "src/" .. name .. ".c" == file and quote(base .. ".o")
            or quote(work .. "/" .. name .. ".o")
    end
    assert(run("mkdir -p " .. quote(base)) == 0)
    local viewer = base .. "/tam-view"
    status, text = run(CC .. " -o " .. quote(viewer) .. " " .. table.concat(objects, " ") .. " "
        .. (os.getenv("LIBS") or ""))
    if status ~= 0 then return "BAD", "the broken viewer does not link:\n" .. text end

    -- Without q the viewer cannot pass "smoke", so this entry skips it.
    if entry.id ~= "quit" then
        status, text = run(test_command("smoke", viewer))
        if status ~= 0 then return "BAD", "the break ruins the whole viewer:\n" .. text end
    end
    if entry.bug then return "todo", "waits for " .. entry.bug end
    if not entry.test then return "todo", "no test yet (" .. tostring(entry.slice) .. ")" end
    status = run(test_command(entry.test, viewer))
    if status == 0 then return "BAD", entry.test .. " still passes on the broken viewer" end
    if status == 2 and entry.test ~= "cli" then return "BAD", "there is no test named " .. entry.test end
    return "ok", entry.test
end

local entries = dofile("tests/keys.lua")
local by_id = {}
for _, entry in ipairs(entries) do
    assert(entry.id:match("^[%w-]+$") and not by_id[entry.id], "bad or repeated id: " .. entry.id)
    by_id[entry.id] = entry
end

if arg[1] == "--one" then
    local result, why = prove(by_id[arg[2]], arg[3])
    -- One write, so that lines from other processes cannot mix with it.
    io.stdout:setvbuf("full")
    io.write(result, "\t", arg[2], "\t", (why:gsub("%s+$", ""):gsub("\n", "\n\t")), "\n")
    os.exit(0)
end

local chosen = {}
if arg[1] and arg[1] ~= "" then
    if not by_id[arg[1]] then
        io.stderr:write("prove: tests/keys.lua has no entry ", arg[1], "\n")
        os.exit(2)
    end
    chosen[1] = by_id[arg[1]]
else
    chosen = entries
end

-- The real viewer must pass first.
local real = BUILD .. "/quick/tam-view"
local ran = {}
for _, entry in ipairs(chosen) do
    if entry.test and not ran[entry.test] then
        ran[entry.test] = true
        local status, text = run(test_command(entry.test, real))
        if status ~= 0 then
            io.stderr:write("prove: ", entry.test, " fails on the real viewer:\n", text)
            os.exit(1)
        end
    end
end

local _, work = run("mktemp -d /tmp/tam-view-prove-XXXXXX")
work = work:gsub("%s+$", "")
assert(work:match("^/tmp/tam%-view%-prove%-%w+$"), "no temporary folder: " .. work)
local ok, message = pcall(function()
    for _, name in ipairs({ "main", "watch", "core", "pager", "window", "interface", "doc" }) do
        local status, text = compile("src/" .. name .. ".c", work .. "/" .. name .. ".o")
        assert(status == 0, text)
    end
    local list = assert(io.open(work .. "/list", "w"))
    for _, entry in ipairs(chosen) do list:write(entry.id, "\n") end
    list:close()
    local _, text = run("xargs -P \"$(nproc)\" -I{} " .. quote(LUA) .. " tools/prove.lua --one {} "
        .. quote(work) .. " < " .. quote(work .. "/list"))
    return text
end)
run("rm -rf " .. quote(work))
if not ok then error(message, 0) end

local tally = { ok = 0, todo = 0, BAD = 0 }
local seen = 0
for line in message:gmatch("[^\n]+") do
    local result = line:match("^(%a+)\t")
    if tally[result] then
        tally[result], seen = tally[result] + 1, seen + 1
    end
    if result ~= "ok" and (result ~= "todo" or arg[1] and arg[1] ~= "") then print(line) end
end
print(("Proved %d, todo %d, bad %d, of %d entries"):format(tally.ok, tally.todo, tally.BAD, #chosen))
os.exit(tally.BAD == 0 and seen == #chosen and 0 or 1)
