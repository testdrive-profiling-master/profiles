--[[
system.document.add "TestDrive Wiki:https://testdrive-profiling-master.github.io/wiki" {
	SetProgram("%TESTDRIVE_PROFILE%Common\\HtmlViewer\\HtmlViewer.dll");
}
--]]

System.CreateDocument("web:TestDrive Wiki", "$(TESTDRIVE_PROFILE)Common\\HtmlViewer\\HtmlViewer.dll",
	{	english="TestDrive Wiki",
		korea="TestDrive 위키"})