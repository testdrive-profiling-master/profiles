System.ConsoleClear()

do
	local ErrorTokens = {
		"*E: ", "%Error", "Error:", "error:", ": error ", "] Error", "undefined reference to ",
		{"*W: ", "warning"}, {"%Warning", "warning"}, {"fatal:", "warning"}, {"warning:", "warning"}, {": warning ", "warning"},
		{"*I: ", 0}, {"Build succeeded.", 0}
	}

	local function Build(sTitle, sCommand, sArgument, sWorkPath)
		print("\27[34m◈ " .. sTitle .. "\27[0m\n")
		if System.Execute(sCommand, sArgument, sWorkPath, ErrorTokens) < 0 then
			error(sTitle .. " : failed.", 0)
		end
	end

	Build("Bake current H/W model", "$(TESTDRIVE_PROFILE)Common\\common\\bake_hw.bat", "", "$(PROJECT)System\\HDL\\")
end

print("\27[34m◈ H/W bake sequence is completed!\27[0m\n")
