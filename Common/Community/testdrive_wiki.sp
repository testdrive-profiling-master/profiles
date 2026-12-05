local __dll		= "$(TESTDRIVE_PROFILE)Common\\HtmlViewer\\HtmlViewer.dll"
local __title	= {
	icon="fa-solid fa-book",
	english="TestDrive Wiki",
	korea="TestDrive 위키"
}
System.CreateDocument("web:TestDrive Wiki", __dll, __title, "https://testdrive-profiling-master.github.io/wiki")
Profile.AddItem("community", nil, __title, "document", "testdrive_wiki.sp")
