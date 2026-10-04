local project_dir = vim.fs.root(0, ".nvim.lua") or vim.fn.getcwd()

-- Project Targets

local presets = { "debug", "develop", "release" }
local preset = "debug"

local targets = { "DoanExample", "DoanTests" }
local target = "DoanExample"

local function target_path()
  return project_dir .. "/build/" .. preset .. "/" .. target
end

-- Project Utilities

local function terminal(command)
  vim.cmd("botright 15new")
  local buffer = vim.api.nvim_get_current_buf()
  local job = vim.fn.jobstart(command, { term = true, cwd = project_dir })

  if job <= 0 then
    vim.api.nvim_buf_delete(buffer, { force = true })
    vim.notify("Could not start: " .. table.concat(command, " "), vim.log.levels.ERROR)
    return
  end

  vim.cmd("startinsert")
end

-- Keyboard Bindings

local MiniClue = require("mini.clue")
vim.list_extend(MiniClue.config.clues, {
  { mode = "n", keys = "<Leader>p", desc = "Project" },
})

vim.keymap.set("n", "<Leader>pc", function()
  terminal({ "cmake", "--preset", preset })
end, { desc = "CMake: Configure" })

vim.keymap.set("n", "<Leader>pb", function()
  terminal({ "cmake", "--build", "--preset", preset })
end, { desc = "CMake: Build" })

vim.keymap.set("n", "<Leader>pr", function()
  terminal({ target_path() })
end, { desc = "CMake: Run" })

vim.keymap.set("n", "<Leader>pd", function()
  terminal({ "lldb", "--", target_path() })
end, { desc = "CMake: Debug" })

vim.keymap.set("n", "<Leader>ps", function()
  vim.ui.select(presets, { prompt = "CMake Preset:" },
    function(choice)
      if choice then
        preset = choice
        vim.notify("CMake Preset: " .. preset)
      end
    end)
end, { desc = "CMake: Preset" })

vim.keymap.set("n", "<leader>pt", function()
  vim.ui.select(targets, { target = "CMake Target:" },
    function(choice)
      if choice then
        target = choice
        vim.notify("CMake Target: " .. target)
      end
    end)
end, { desc = "CMake: Target" })
