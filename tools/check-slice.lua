#!/usr/bin/env lua5.5
-- check-slice.lua: the gate for one test slice of
-- plans/P06-tests-before-the-port.md.
--
-- Usage: make check-slice SLICE=VT01
--
-- Run it before the commit, with the slice's records already written. It
-- compares the working files with HEAD and fails when
--   * a file outside the slice changed, above all the viewer in src/,
--   * the list of keys lost an entry or a break was altered,
--   * an entry of the slice has neither a test of its own nor a bug record,
--   * a line of an older test was changed or removed, or a test sleeps,
--   * VERSION, ROADMAP.md, the plan or the work record is missing its update.
-- Then it runs make test, make prove, make sanitize, and the key tests
-- 20 times. The slowest three run side by side.

local PLAN = "plans/P06-tests-before-the-port.md"
local LIST, TESTS = "tests/keys.lua", "tests/test-keys.c"
local TIMES = 20

local slice = arg[1]
if not slice or not slice:match("^VT0[1-6]$") then
    io.stderr:write("usage: make check-slice SLICE=VT01 (to VT06)\n")
    os.exit(2)
end

local problems = 0
local function problem(...)
    problems = problems + 1
    print("PROBLEM: " .. string.format(...))
end

-- Run a shell command. Returns its exit status and output.
local function run(command)
    local pipe = assert(io.popen("{ " .. command .. "\n} 2>&1; echo \"=$?\""))
    local text = pipe:read("a")
    pipe:close()
    local output, status = text:match("^(.*)=(%d+)\n$")
    return tonumber(status), output
end

local function git(command)
    local status, text = run("git " .. command)
    if status ~= 0 then error("git " .. command .. ": " .. text, 0) end
    return text
end

local function read(path)
    local file = io.open(path, "rb")
    if not file then return "" end
    local text = file:read("a")
    file:close()
    return text
end

local function load_list(text, name)
    local chunk, why = load(text, name, "t", {})
    if not chunk then
        problem("%s cannot be read: %s", name, why)
        return {}
    end
    return chunk()
end

local function finish()
    if problems > 0 then
        print(("%s is not ready: %d problem(s). Do not commit it as done."):format(slice, problems))
        os.exit(1)
    end
end

-- 1. Only the slice's files changed.
local changed = git("diff --name-only HEAD") .. git("ls-files --others --exclude-standard")
local new_record = false
for path in changed:gmatch("[^\n]+") do
    local mine = path == LIST or path == TESTS or path == PLAN or path == "VERSION"
        or path == "ROADMAP.md" or path:match("^work/") or path:match("^bugs/")
    if not mine then
        problem("%s changed, and is not part of a test slice. If the change is yours, undo it;"
            .. " if not, another session is working here: stop and tell Fred", path)
    end
end
for path in (git("diff --name-only --diff-filter=A HEAD") .. git("ls-files --others --exclude-standard"))
    :gmatch("[^\n]+") do
    if path:match("^work/W%d+%-") then new_record = true end
end

-- Nor did an earlier slice's commit touch the viewer or the checks.
local commits = git("log --format=%h --grep='^VT0[1-6]' -- src include tools Makefile"
    .. " tests/cli.sh tests/test-pty.c tests/pty-harness.h tests/pty-settle.h")
for commit in commits:gmatch("%S+") do
    problem("commit %s of a test slice changed the viewer or the checks; tell Fred", commit)
end

-- 2. The list kept every entry and every break.
local old = load_list(git("show HEAD:" .. LIST), "the committed " .. LIST)
local new = load_list(read(LIST), LIST)
local by_id = {}
for _, entry in ipairs(new) do
    if by_id[entry.id] then problem("%s: %s is listed twice", LIST, entry.id) end
    by_id[entry.id] = entry
end
for _, before in ipairs(old) do
    local now = by_id[before.id]
    if not now then
        problem("%s: the entry %s is gone", LIST, before.id)
    else
        for _, field in ipairs({ "keys", "does", "slice", "file", "find", "replace" }) do
            if now[field] ~= before[field] then
                problem("%s: %s of %s was changed", LIST, field, before.id)
            end
        end
        if before.test and now.test ~= before.test then
            problem("%s: the test of %s was changed", LIST, before.id)
        end
        if before.slice ~= slice and (now.test ~= before.test or now.bug ~= before.bug) then
            problem("%s: %s belongs to another slice", LIST, before.id)
        end
    end
end

-- 3. Every entry of the slice has its own test, or a bug record.
local users = {}
for _, entry in ipairs(new) do
    if entry.test then users[entry.test] = (users[entry.test] or 0) + 1 end
end
local count, bugs = 0, 0
for _, entry in ipairs(new) do
    if entry.slice == slice then
        count = count + 1
        if entry.bug then
            bugs = bugs + 1
            if not entry.bug:match("^bugs/B%d+%-[%w-]+%.md$") or read(entry.bug) == "" then
                problem("%s: %s names no bug record in bugs/", LIST, entry.id)
            end
        elseif not entry.test then
            problem("%s has no test yet", entry.id)
        elseif entry.test == "test-pty" or entry.test == "cli" or entry.test == "smoke"
            or users[entry.test] > 1 then
            problem("%s needs a test of its own, not %s", entry.id, entry.test)
        end
    end
end

-- 4. test-keys.c only grew, and no test sleeps.
local removed = tonumber(git("diff --numstat HEAD -- " .. TESTS):match("^%d+%s+(%d+)") or "0")
if removed > 0 then
    problem("%s: %d existing line(s) were changed or removed; only add lines", TESTS, removed)
end
for line in git("diff HEAD -- " .. TESTS):gmatch("[^\n]+") do
    local added = line:match("^%+([^+].*)")
    if added and (added:match("sleep%s*%(") or added:match("alarm%s*%(") or added:match("poll%s*%(")) then
        problem("%s: a test waits for time, not for the screen: %s", TESTS, added)
    end
end

-- 5. The records.
local version = read("VERSION"):gsub("%s+$", "")
if version == git("show HEAD:VERSION"):gsub("%s+$", "") then problem("VERSION was not raised") end
if not read("ROADMAP.md"):find("\n| **" .. version .. "** | " .. slice .. "[^\n]*| Done %(")
    and not read("ROADMAP.md"):find("\n| %*%*" .. version:gsub("%.", "%%.") .. "%*%* | " .. slice .. "[^\n]*| Done %(") then
    problem("ROADMAP.md has no row for %s, %s, marked Done (date)", version, slice)
end
local entry_text = read(PLAN):match("\n### " .. slice .. " .-\n(.-)\n### ") or ""
if not entry_text:match("%*%*Status:%*%* done %d%d%d%d%-%d%d%-%d%d, " .. version:gsub("%.", "%%.")) then
    problem("%s: the Status of %s is not \"done <date>, %s\"", PLAN, slice, version)
end
if not new_record then problem("there is no new record work/W<n>-<name>") end
if not changed:find("work/WHATNOW", 1, true) then problem("work/WHATNOW was not revised") end
finish()

-- 6. The tests.
print(("%s: %d entries, %d with a bug record. Running the tests."):format(slice, count, bugs))
local status, text = run("make test")
if status ~= 0 then
    problem("make test failed:\n%s", text)
    finish()
end
local listed = {}
for name in select(2, run("build/test-keys --list")):gmatch("%S+") do
    listed[name] = true
    if name ~= "smoke" and not users[name] then problem("the test %s belongs to no entry of %s", name, LIST) end
end
for name in pairs(users) do
    if name ~= "test-pty" and name ~= "cli" and not listed[name] then
        problem("%s names a test that does not exist: %s", LIST, name)
    end
end
finish()

local jobs = {
    { "make prove", "make prove" },
    { "make sanitize", "make sanitize" },
    { "the key tests, " .. TIMES .. " times",
        "seq " .. TIMES .. " | xargs -P 4 -I{} build/test-keys build/quick/tam-view" },
}
for _, job in ipairs(jobs) do
    job.pipe = assert(io.popen("{ " .. job[2] .. "\n} 2>&1; echo \"=$?\""))
end
for _, job in ipairs(jobs) do
    local output, code = job.pipe:read("a"):match("^(.*)=(%d+)\n$")
    job.pipe:close()
    if code == "0" then print("passed: " .. job[1]) else problem("%s failed:\n%s", job[1], output) end
end
finish()
print(slice .. " is ready to commit. Start the commit message with \"" .. slice .. ": \".")
