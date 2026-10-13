local project_dir = vim.fs.root(0, ".nvim.lua") or vim.fn.getcwd()

-- Project Targets

local configs = { "debug", "develop", "release" }
local config = "debug"

local targets = { "DoanExample", "DoanTests" }
local target = "DoanExample"

local function target_path()
  return project_dir .. "/build/" .. config .. "/" .. target
end

-- Project Utilities

local function terminal(command)
  vim.cmd("botright 15new")
  local buffer = vim.api.nvim_get_current_buf()
  local job = vim.fn.jobstart({ "sh", "-c", command }, { term = true, cwd = project_dir })

  if job <= 0 then
    vim.api.nvim_buf_delete(buffer, { force = true })
    vim.notify("Could not start: " .. command, vim.log.levels.ERROR)
    return
  end

  vim.api.nvim_create_autocmd("TermClose", {
    buffer = buffer,
    once = true,
    callback = function()
      vim.cmd("stopinsert")
    end,
  })

  vim.cmd("startinsert")
end

local function update_config_symlink()
  local build_dir = project_dir .. "/build/" .. config
  local source_link = build_dir .. "/compile_commands.json"
  local target_link = project_dir .. "/compile_commands.json"

  if vim.fn.filereadable(source_link) ~= 1 then
    return
  end

  vim.fn.delete(target_link)
  vim.fn.system({ "ln", "-s", source_link, target_link })
end

local function build_and_run(build_target, command)
  terminal("cmake --build --preset " .. config .. " --target " .. build_target .. " && " .. command)
  update_config_symlink()
end

-- Keyboard Bindings

local MiniClue = require("mini.clue")
vim.list_extend(MiniClue.config.clues, {
  { mode = "n", keys = "<Leader>p", desc = "Project" },
})

vim.keymap.set("n", "<Leader>pc", function()
  terminal("cmake --preset " .. config)
  update_config_symlink()
end, { desc = "CMake: Configure" })

vim.keymap.set("n", "<Leader>pb", function()
  terminal("cmake --build --preset " .. config .. " --target " .. target)
  update_config_symlink()
end, { desc = "CMake: Build" })

vim.keymap.set("n", "<Leader>pB", function()
  terminal("cmake --build --preset " .. config .. " --target " .. target .. " --clean-first")
  update_config_symlink()
end, { desc = "CMake: Rebuild" })

vim.keymap.set("n", "<Leader>px", function()
  terminal("cmake --build --preset " .. config .. " --target clean")
end, { desc = "CMake: Clean" })

vim.keymap.set("n", "<Leader>pX", function()
  terminal("for preset in " .. table.concat(configs, " ") .. "; do cmake --build --preset $preset --target clean; done")
end, { desc = "CMake: Clean All" })

vim.keymap.set("n", "<Leader>pD", function()
  build_and_run(target, vim.fn.shellescape(target_path()))
end, { desc = "CMake: Run" })

vim.keymap.set("n", "<Leader>pd", function()
  build_and_run(target, "lldb -- " .. vim.fn.shellescape(target_path()))
end, { desc = "CMake: Debug" })

vim.keymap.set("n", "<Leader>pu", function()
  build_and_run("DoanTests", "ctest --preset " .. config)
end, { desc = "CMake: Test" })

vim.keymap.set("n", "<Leader>ps", function()
  vim.ui.select(configs, { prompt = "CMake Config:" },
    function(choice)
      if choice then
        config = choice
        update_config_symlink()
      end
    end)
end, { desc = "CMake: Config" })

vim.keymap.set("n", "<leader>pt", function()
  vim.ui.select(targets, { target = "CMake Target:" },
    function(choice)
      if choice then
        target = choice
        vim.notify("CMake Target: " .. target)
      end
    end)
end, { desc = "CMake: Target" })

-- Auto Commands

update_config_symlink()
