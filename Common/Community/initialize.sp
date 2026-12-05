ProfileTree("Community"):AddItem("network", "TestDrive Wiki", "testdrive_wiki.sp")
ProfileTree("System"):AddItem("profile", "MinGW Shell", "%TESTDRIVE_DIR%bin\\msys64\\ucrt64.exe")

Profile.Call("testdrive_wiki.sp")

if lfs.attributes("..\\private\\initialize.sp", "mode") == "file" then
	Profile.Call("..\\private\\initialize.sp")
end
