local Arg = ArgTable("Version file generator.")

Arg:AddOption		("MAJOR", "m", "major", "count up major version")
Arg:AddOption		("MINOR", "n", "minor", "count up minor version")
Arg:AddOption		("PATCH", "c", "patch", "count up version patch")
Arg:AddOption		("GIT_TAG", "t", "git_tag", "follow latest git tag version")
Arg:AddRemark		(nil, "MAJOR/MINOR option will be ignored.")
Arg:AddOptionString	("PREFIX", "", "p", "prefix", "prefix", "Set prefix string")
Arg:AddOptionString ("code_hash", "", nil, "hash", "code_hash", "Generate code hash")
Arg:AddOptionFile	("version_file", nil, nil, nil, "version_file", "version file")

if (Arg:DoParse() == false) then
	return
end

-- parameters
local	bUpMajor		= Arg:GetOption("MAJOR")
local	bUpMinor		= Arg:GetOption("MINOR")
local	bUpPatch		= Arg:GetOption("PATCH")
local	bGitTag			= Arg:GetOption("GIT_TAG")
local	sPREFIX			= Arg:GetOptionString("PREFIX")
local	sCodeHashList	= String(Arg:GetOptionString("code_hash"))
local	sFileName		= Arg:GetOptionFile("version_file", 0)
local	sBuild			= "BUILD"

if sFileName == nil then
	sFileName	= "version.inl"
end

if #sPREFIX ~= 0 then
	 sPREFIX	= String(sPREFIX)
	 sPREFIX:MakeUpper()
	sPREFIX		= sPREFIX.s .. "_"
end

-- 
local	f 		= TextFile()
iVersionMajor	= 0
iVersionMinor	= 1
iVersionPatch	= 0
sDATE			= os.date("%d %B %Y")	-- today
sDATE_prev		= nil
local bVersionUpdate	= false

-- make code hash
local sCodeHash		 = nil
local sCodeHash_prev = nil
if sCodeHashList:IsEmpty() == false then
	local sFile		= sCodeHashList:Tokenize(" \t")
	local iHash		= 0xcbf29ce484222325		-- FNV-1a 64 bit : offset basis

	-- hash = hash * 65599 + byte (mod 2^32) : exact with integers, and with the numbers of an old Lua (below 2^53)
	while sFile:IsEmpty() == false do
		local f = io.open(sFile.s, "rb")
		if not f then
			LOGE("File is not found : " .. sFile.s)
		end
		local sData = f:read("*a"):gsub("\r\n", "\n")
		f:close()
		for i = 1, #sData do
			iHash = (iHash ~ sData:byte(i)) * 0x100000001b3
		end
	
		sFile = sCodeHashList:Tokenize(" \t")
	end

	sCodeHash = string.format("0x%016XUL", iHash)
end

-- get version number
if f:Open(sFileName) then
	while f:IsEOF() == false do
		local	s = String(f:Get(true))
		if s:CompareFront("#define") then
			s:CutFront("#define", false)
			local	def_name	= s:Tokenize(" \t\r\n").s
			local	def_value	= s:Tokenize(" \t\r\n").s
			local	iNumber		= tonumber(def_value)
			
			if def_name == (sPREFIX .. "VERSION_MAJOR") then
				iVersionMajor	= iNumber
			elseif def_name == (sPREFIX .. "VERSION_MINOR") then
				iVersionMinor	= iNumber
			elseif def_name == (sPREFIX .. "VERSION_BUILD") then
				iVersionPatch	= iNumber
			elseif def_name == (sPREFIX .. "VERSION_PATCH") then
				sBuild = "PATCH"
				iVersionPatch	= iNumber
			elseif def_name == (sPREFIX .. "VERSION_HASH") then
				sCodeHash_prev = def_value
			elseif def_name == (sPREFIX .. "VERSION_DATE") then
				def_value = String(def_value)
				def_value:Trim(" \"")
				sDATE_prev	= def_value.s
			end
		end
	end
	f:Close()
else
	LOGI("Start Initial.")
end

if sCodeHash_prev ~= sCodeHash then
	bVersionUpdate	= true
end

if bUpMajor then
	iVersionMajor	= iVersionMajor + 1
	iVersionMinor	= 0
	iVersionPatch	= 0
	bVersionUpdate	= true
elseif bUpMinor then
	iVersionMinor	= iVersionMinor + 1
	iVersionPatch	= 0
	bVersionUpdate	= true
elseif bUpPatch then
	iVersionPatch	= iVersionPatch + 1
	bVersionUpdate	= true
end

if (bVersionUpdate == false) and (sDATE_prev ~= nil) then
	sDATE = sDATE_prev
end

if bGitTag then
	-- tag date
	local sTag = String(exec("git log -1 --format=%cd --date=format:\"%d %B %Y\""))
	sTag:Trim(" \t\r\n")
	sDATE = sTag.s
	if sDATE ~= sDATE_prev then
		bVersionUpdate	= true
	end
	
	-- tag version
	sTag.s = exec("git describe --tags --abbrev=0")
	sTag:Trim(" \t\r\n")
	
	if sTag:CompareFront("fatal:") == false then
		sTag:MakeLower()
		local sDelim	= " abcdefghijklmnopqrstuvwxyz#@()[]{}./\\\t\r\n"
		local iNumber	= 0
		iNumber			= tonumber(sTag:Tokenize(sDelim).s)
		if iVersionMajor ~= iNumber then
		iVersionMajor	= iNumber
		bVersionUpdate	= true
		end
		iNumber			= tonumber(sTag:Tokenize(sDelim).s)
		if iVersionMinor ~= iNumber then
		iVersionMinor	= iNumber
		bVersionUpdate	= true
		end
		iNumber			= tonumber(sTag:Tokenize(sDelim).s)
		if iVersionPatch ~= iNumber then
		iVersionPatch	= iNumber
		bVersionUpdate	= true
		end
	end
	
	if bVersionUpdate then
		LOGI("Git TAG(" .. sTag.s .. ") applied : v" .. tostring(iVersionMajor) .. "." .. tostring(iVersionMinor) .. "." .. tostring(iVersionPatch))
	end
elseif bVersionUpdate then
	LOGI("Version : v" .. tostring(iVersionMajor) .. "." .. tostring(iVersionMinor) .. "." .. tostring(iVersionPatch))
end

-- save version number
if bVersionUpdate then
	f:Create(sFileName)
	f:Put("#define		" .. sPREFIX .. "VERSION_MAJOR    " .. tostring(iVersionMajor) .. "\n")
	f:Put("#define		" .. sPREFIX .. "VERSION_MINOR    " .. tostring(iVersionMinor) .. "\n")
	f:Put("#define		" .. sPREFIX .. "VERSION_" .. sBuild .. "    " .. tostring(iVersionPatch) .. "\n")
	if sCodeHash ~= nil then
		f:Put("#define		" .. sPREFIX .. "VERSION_HASH     " .. sCodeHash .. "\n")
	end
	f:Put("#define		" .. sPREFIX .. "VERSION          \"" .. tostring(iVersionMajor) .. "." .. tostring(iVersionMinor) .. "." .. tostring(iVersionPatch) .. "\"\n")
	f:Put("#define		" .. sPREFIX .. "VERSION_DATE     \"" .. sDATE .. "\"\n")
	f:Close()
end