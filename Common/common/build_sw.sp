System.ConsoleClear()
do
	local sProssorCount = String()
	sProssorCount:GetEnvironment("NUMBER_OF_PROCESSORS")
	sProssorCount = sProssorCount.s

	local ErrorTokens = {
		"*E: ", "error:", ": error ", "] Error", "undefined reference to ",
		{"*W: ", "warning"}, {"warning:", "warning"}, {": warning ", "warning"},
		{"*I: ", 0}, {"Build succeeded.", 0}
	}

	local function Build(sTitle, sCommand, sArgument, sWorkPath)
		print("\27[34m◈ " .. sTitle .. " build\27[0m\n")
		if System.Execute(sCommand, sArgument, sWorkPath, ErrorTokens) < 0 then
			error(sTitle .. " build is failed.", 0)
		end
	end

	if lfs.attributes(System.ProjectPath .. "System\\SubSystems\\Simulation\\SimSystem\\", "mode") == "directory" then
		Build("Simulation Sub-system", "mingw32-make", "-j " .. sProssorCount, "$(PROJECT)System\\SubSystems\\Simulation\\SimSystem\\")
	end

	if lfs.attributes(System.ProjectPath .. "System\\SubSystems\\PCIeDriver\\", "mode") == "directory" then
		Build("Driver(PCIe) Sub-system", "mingw32-make", "-j " .. sProssorCount, "$(PROJECT)System\\SubSystems\\PCIeDriver\\")
	end

	Build("Application", "HierarchicalMake", ". -arg \"-j " .. sProssorCount .. "\"", "$(PROJECT)Application\\")
end

print("\27[34m◈ S/W build sequence is completed!\27[0m\n")
