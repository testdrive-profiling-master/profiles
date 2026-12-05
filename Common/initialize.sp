Profile.AddFolder(nil, "system", {english = "System", korea = "시스템"})
--Profile.AddFolder("build", "build_driver", {english = "Driver Build", korea = "드라이버 빌드"})

Profile.AddItem("build", "build_all", {"Build All", korea = "전체 빌드"}, "run", "common\\build_all.sp");
Profile.AddItem("build", "cleanup", {"Clean up", korea = "정리"}, "run", "common\\cleanup.sp");
Profile.AddItem("build", nil, {"Build S/W", korea = "S/W 빌드"}, "run", "common\\build_sw.sp");

do
	local use_hw_build = (lfs.attributes(System.ProjectPath .. "System\\HDL\\", "mode") == "directory")
	
	if use_hw_build then
		Profile.AddItem("build", nil, {"Build H/W", korea = "H/W 빌드"}, "run", "common\\build_hw.sp");
		Profile.AddItem("build", nil, {"Bake H/W model", korea = "H/W 모델 굽기"}, "run", "common\\bake_hw.sp");
		Profile.AddItem("build", nil, {"View current DPI functions (Need to run 'build H/W')", korea = "현재 DPI 함수들 보기 ('H/W 빌드' 선행 필요)"}, "run", "common\\view_dpi_functions.sp");
	end
	
	Profile.AddItem("system", nil, {"MinGW Shell", korea = "MinGW 쉘"}, "terminal", "$(TESTDRIVE_DIR)bin\\msys64\\ucrt64.exe");
	
	if use_hw_build then
		Profile.AddItem("system", nil, {"View simulation wave-form", korea = "시뮬레이션 파형 보기"}, "wave-square", "common\\view_sim_wave.bat");
	end

	Profile.AddItem("system", nil, {"View system memory", korea = "시스템 메모리 보기"}, "newspaper:red", "common\\view_system_memory.sp");
end

Profile.Run("common\\qemu_initialize.sp")

Profile.AddFolder(nil, "document", {english = "Document", korea = "문서"})
Profile.AddFolder("document", "community", {english = "Community", korea = "커뮤니티"})
Profile.Run("Community\\testdrive_wiki.sp")


-- Do user specific initialization
if lfs.attributes(System.ProjectPath .. "Profiles\\common\\initialize.sp", "mode") == "file" then
	Profile.Run("%PROJECT%Profiles\\common\\initialize.sp")
end
