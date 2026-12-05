Profile.AddFolder("system", "qemu", {english = "QEMU evironment", korea = "QEMU 환경"}, true)

do
	local qemu_path = System.ProjectPath .. "Program/qemu/"

	for file in lfs.dir(qemu_path) do
		local sFile = String(file)
		if sFile:CompareFront(".") == false then
			local ini_path = qemu_path .. file .. "/qemu_testdrive.ini"
			if lfs.IsExist(ini_path) then
				local sTitle = String()
				sTitle:GetEnvironment( "TITLE@QEMU@".. ini_path)
				if sTitle:IsEmpty() then
					sTitle.s = file
				end
				
				local qemu_sp_path = qemu_path .. file .."/qemu.sp"
				
				local f = TextFile()
				f:Create(qemu_sp_path)
				f:Put(
					"System.ConsoleClear()\n" ..
					"LOGI(\"" .. sTitle.s .. " is running...\")\n" ..
					"System.Execute(\"qemu_testdrive.bat\", nil, \".\", {\"*E: \", \" Error\", {\"*I: \",0}, {\"*W: \",\"warning\"}})\n"
				)
				f:Close()
				Profile.AddItem("qemu", nil, sTitle.s, "plane-departure:green", qemu_sp_path)
			end
		end
	end
end

