#lua
System.ConsoleClear()

do
	local sProssorCount = String()
	sProssorCount:GetEnvironment("NUMBER_OF_PROCESSORS")
	sProssorCount = sProssorCount.s
	local iHDLBuildCount = math.floor(tonumber(sProssorCount) / 3)
	if iHDLBuildCount < 1 then
		iHDLBuildCount = 1
	elseif iHDLBuildCount > 4 then
		iHDLBuildCount = 4	-- suppressing to low, because hardware C++ sources can be very large in size.
	end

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

	if lfs.attributes(System.ProjectPath .. "System\\HDL\\", "mode") == "directory" then
		Build("HDL to C++ conversion (Verilator : https://www.veripool.org/wiki/verilator)", "$(TESTDRIVE_PROFILE)Common\\common\\build_hw.bat", "", "$(PROJECT)System\\HDL\\")
	end

	if lfs.attributes(System.ProjectPath .. "System\\SubSystems\\Simulation\\SimHDL\\", "mode") == "directory" then
		Build("Simulation HDL module build", "mingw32-make", "-j " .. iHDLBuildCount, "$(PROJECT)System\\SubSystems\\Simulation\\SimHDL\\")
	end

	if lfs.attributes(System.ProjectPath .. "System\\SubSystems\\Simulation\\SimSystem\\", "mode") == "directory" then
		Build("Simulation Sub-system build", "mingw32-make", "-j " .. sProssorCount, "$(PROJECT)System\\SubSystems\\Simulation\\SimSystem\\")
	end

	if lfs.attributes(System.ProjectPath .. "System\\SubSystems\\PCIeDriver\\", "mode") == "directory" then
		Build("Driver(PCIe) Sub-system build", "mingw32-make", "-j " .. sProssorCount, "$(PROJECT)System\\SubSystems\\PCIeDriver\\")
	end

	Build("Application build", "HierarchicalMake", ". -arg \"-j " .. sProssorCount .. "\"", "$(PROJECT)Application\\")
end

print("\27[34m◈ Build all sequence is completed!\27[0m\n")
