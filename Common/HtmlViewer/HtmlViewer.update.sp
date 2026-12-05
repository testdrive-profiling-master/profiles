-- Build HtmlViewer.dll again : run by TestDrive when the dll can not be used (not found, or built for another version)
local sWorkPath		= ".\\Document\\"
local Tokens		= {"error:", "] Error", "undefined reference to ", {"warning:", "warning"}}

if System.Execute("mingw32-make", "clean", sWorkPath) < 0 or System.Execute("mingw32-make", "-j", sWorkPath, Tokens) < 0 then
	error("HtmlViewer : build is failed.", 0)
end
