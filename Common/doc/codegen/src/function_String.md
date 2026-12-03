# String class

'@<b>String@</b>' is a string manipulation class provided by codegen. \
It wraps a Lua string and provides various functions for searching, replacing, tokenizing, trimming, file reading, \
environment variable access and character set conversion.
Most functions modify the string object itself, and all positions are 0-based index.

```lua
local s = String("Hello world.")	-- create String object with initial text
local e = String()					-- create empty String object
print(s.s)							-- "Hello world."
```
:::Note
The constructor argument can be nil, a Lua string or any value which can be converted to a string.

 
## String.s
Property : @<code:lua>String.s@</code>

Get or set the contents of the String object as a Lua string. \
Setting a new value also resets the tokenize position(@<code:lua>String.TokenizePos@</code>) to 0.
```lua
local s = String()
s.s = "abc"
print(s.s)		-- "abc"
```

 
## String:Replace
Function : @<code:lua>bool String:Replace(sSearch, sReplace, bRecursive)@</code>

Replaces '@<b>sSearch@</b>' string with '@<b>sReplace@</b>' string.
* sSearch : string to search.
* sReplace : string to replace with. (If empty string, the found string is just deleted.)
* bRecursive : (optional) If true, all occurrences are replaced. Otherwise only the first occurrence is replaced. (default : false)
* Return : true if any string is replaced.
```lua
local s = String("a.b.c")
s:Replace(".", "/")			-- "a/b.c"
s:Replace(".", "/", true)	-- "a/b/c"
```

 
## String:ReplaceVariable
Function : @<code:lua>bool String:ReplaceVariable(sSearch, sReplace)@</code>

Replaces all occurrences of the variable name '@<b>sSearch@</b>' with '@<b>sReplace@</b>'. \
Unlike @<code:lua>Replace@</code>, it only replaces a whole word. \
If the found string is adjacent to an alphabet, a digit or '_' character, it is not replaced.
* sSearch : variable name to search.
* sReplace : string to replace with.
* Return : true if any variable is replaced.
```lua
local s = String("width = width_max + width")
s:ReplaceVariable("width", "W")		-- "W = width_max + W"
```

 
## String:Append
Function : @<code:lua>String:Append(sStr)@</code>

Appends '@<b>sStr@</b>' string to the end of the string.
```lua
local s = String("Hello")
s:Append(" world.")		-- "Hello world."
```

 
## String:Length
Function : @<code:lua>int String:Length()@</code>

Returns the length of the string in bytes.
```lua
print(String("abc"):Length())	-- 3
```

 
## String:Compare
Function : @<code:lua>int String:Compare(sStr)@</code>

Compares the string with '@<b>sStr@</b>'. \
When digits appear at the same position on both strings, the whole digit sequences are compared as numbers. (natural order comparison, ex. "file2" < "file10") \
Numbers of any length can be compared, and leading zeros are ignored. If the numbers are the same but written differently(ex. "01" and "1"), they are compared character by character. \
If '@<b>sStr@</b>' is nil, it is treated as an empty string.
* Return : 0 if both are the same, -1 if this string is greater than '@<b>sStr@</b>', 1 if this string is less than '@<b>sStr@</b>'.
```lua
print(String("file10"):Compare("file2"))	-- -1
print(String("abc"):Compare("abc"))			-- 0
```

 
## String:CompareFront
Function : @<code:lua>bool String:CompareFront(sStr)@</code>

Checks whether the string starts with '@<b>sStr@</b>'.
* Return : true if the string starts with '@<b>sStr@</b>'. (false if either string is empty)
```lua
print(String("main.cpp"):CompareFront("main"))	-- true
```

 
## String:CompareBack
Function : @<code:lua>bool String:CompareBack(sStr)@</code>

Checks whether the string ends with '@<b>sStr@</b>'.
* Return : true if the string ends with '@<b>sStr@</b>'. (false if either string is empty)
```lua
print(String("main.cpp"):CompareBack(".cpp"))	-- true
```

 
## String:RetrieveTag
Function : @<code:lua>int String:RetrieveTag(tTagList)@</code>

Searches the string in the tag list table '@<b>tTagList@</b>', and returns the matched index.
* tTagList : Lua array table of strings.
* Return : 1-based index of the matched tag, or 0 if not found.
```lua
local s = String("green")
print(s:RetrieveTag({"red", "green", "blue"}))	-- 2
```

 
## String:IsEmpty
Function : @<code:lua>bool String:IsEmpty()@</code>

Returns true if the string is empty.

 
## String:CutFront
Function : @<code:lua>bool String:CutFront(sStr, bRecursive)@</code>

Finds '@<b>sStr@</b>' and deletes everything from the beginning of the string to the end of the found '@<b>sStr@</b>'.
* sStr : string to search.
* bRecursive : (optional) If true, the last occurrence of '@<b>sStr@</b>' is used. Otherwise the first occurrence is used. (default : false)
* Return : true if '@<b>sStr@</b>' is found and deleted.
```lua
local s = String("a/b/c.txt")
s:CutFront("/")			-- "b/c.txt"
s = String("a/b/c.txt")
s:CutFront("/", true)	-- "c.txt" (get file name)
```
:::Note
The tokenize position(@<code:lua>String.TokenizePos@</code>) is reset to 0.

 
## String:CutBack
Function : @<code:lua>bool String:CutBack(sStr, bRecursive)@</code>

Finds '@<b>sStr@</b>' and deletes everything from the found '@<b>sStr@</b>' to the end of the string.
* sStr : string to search.
* bRecursive : (optional) If true, the first occurrence of '@<b>sStr@</b>' is used. Otherwise the last occurrence is used. (default : false)
* Return : true if '@<b>sStr@</b>' is found and deleted.
```lua
local s = String("a/b/c.txt")
s:CutBack("/")			-- "a/b" (get directory path)
s = String("a/b/c.txt")
s:CutBack("/", true)	-- "a"
```
:::Note
The tokenize position(@<code:lua>String.TokenizePos@</code>) is reset to 0.

 
## String:ReadFile
Function : @<code:lua>bool String:ReadFile(sFileName, bUseComment)@</code>

Reads the whole contents of the text file '@<b>sFileName@</b>' into the string. \
Previous contents of the string are cleared.
* sFileName : text file path to read.
* bUseComment : (optional) reserved. (default : false)
* Return : true if the file is read successfully.
```lua
local s = String()
if s:ReadFile("main.lua") then
	print(s.s)
end
```

 
## String:Trim
Function : @<code:lua>String:Trim(sDelim)@</code>

Removes all characters included in '@<b>sDelim@</b>' from both the beginning and the end of the string.
* sDelim : set of characters to remove. (If nil, nothing is changed.)
```lua
local s = String("  \tHello world.\r\n")
s:Trim(" \t\r\n")		-- "Hello world."
```

 
## String:TrimLeft
Function : @<code:lua>String:TrimLeft(sDelim)@</code>

Removes all characters included in '@<b>sDelim@</b>' from the beginning of the string.
```lua
local s = String("0012")
s:TrimLeft("0")		-- "12"
```

 
## String:TrimRight
Function : @<code:lua>String:TrimRight(sDelim)@</code>

Removes all characters included in '@<b>sDelim@</b>' from the end of the string.
```lua
local s = String("1.500")
s:TrimRight("0")	-- "1.5"
```

 
## String:Tokenize
Function : @<code:lua>String String:Tokenize(sDelim)@</code>

Gets the next token from the current tokenize position(@<code:lua>String.TokenizePos@</code>) and moves the position after the token. \
The original string is not changed.
* sDelim : (optional) set of delimiter characters. Leading delimiters are skipped, and the token ends at the next delimiter. \
If omitted(nil), the string is tokenized like a lexer. (white spaces are skipped, and a quoted string(escaped characters like '\"' and '\\' inside the string are kept), a word/number(alphabet, digit, '.', '_') or a single symbol character is returned as a token.)
* Return : the token as a String object. When there is no more token, an empty String is returned and @<code:lua>String.TokenizePos@</code> becomes -1.
```lua
local s = String("red, green,blue")
while s.TokenizePos >= 0 do
	local tok = s:Tokenize(", ")
	if tok:IsEmpty() == false then
		print(tok.s)	-- "red", "green", "blue"
	end
end
```
```lua
local s = String("x = func(\"a b\", 10);")
-- lexer mode tokens : x, =, func, (, "a b", ,, 10, ), ;
while true do
	local tok = s:Tokenize()
	if s.TokenizePos < 0 then break end
	print(tok.s)
end
```

 
## String:TokenizeVariable
Function : @<code:lua>String String:TokenizeVariable(sExpression)@</code>

Searches the next variable block described by '@<b>sExpression@</b>' from the current tokenize position, \
and returns the text before the variable block. \
The found variable block is @<b>removed@</b> from the string, and the variable name inside the block can be retrieved by @<code:lua>String:GetVariable()@</code>.
* sExpression : variable block expression, the variable position is marked by '*'. (ex. "$(*)", "${*}", "[*]") \
The end tag is searched considering nested brackets and quoted strings.
* Return : text from the current position to the variable block. A block without the end tag or with empty contents(ex. "$()") is not recognized. If no more variable block is found, \
the remaining text is returned, @<code:lua>String:GetVariable()@</code> becomes empty and @<code:lua>String.TokenizePos@</code> becomes -1.
```lua
local s = String("Hello $(name), age $(age).")
while s.TokenizePos >= 0 do
	local txt = s:TokenizeVariable("$(*)")
	print(txt.s, s:GetVariable().s)
end
-- "Hello "	"name"
-- ", age "	"age"
-- "."		""
```

 
## String:GetVariable
Function : @<code:lua>String String:GetVariable()@</code>

Returns the variable name found by the last @<code:lua>String:TokenizeVariable()@</code> call, as a String object.

 
## String:TokenizePos
Property : @<code:lua>String.TokenizePos@</code>

Get or set the current tokenize position (0-based) used by @<code:lua>Tokenize@</code> and @<code:lua>TokenizeVariable@</code>. \
It becomes -1 when there is no more token. \
Set it to 0 to restart tokenizing from the beginning.
:::Note
Most of the modifying functions (@<code:lua>Replace@</code>, @<code:lua>Trim@</code>, @<code:lua>CutFront@</code>, @<code:lua>clear@</code>, etc.) reset the tokenize position to 0.

 
## String:DeleteFront
Function : @<code:lua>bool String:DeleteFront(sStr)@</code>

Finds the first occurrence of '@<b>sStr@</b>' and deletes it.
* Return : true if '@<b>sStr@</b>' is found and deleted.
```lua
local s = String("a.b.c")
s:DeleteFront(".")	-- "ab.c"
```

 
## String:DeleteBack
Function : @<code:lua>bool String:DeleteBack(sStr)@</code>

Finds the last occurrence of '@<b>sStr@</b>' and deletes it.
* Return : true if '@<b>sStr@</b>' is found and deleted.
```lua
local s = String("a.b.c")
s:DeleteBack(".")	-- "a.bc"
```

 
## String:DeleteBlock
Function : @<code:lua>bool String:DeleteBlock(sExpression, iPos)@</code>

Finds a block described by '@<b>sExpression@</b>' from position '@<b>iPos@</b>' and deletes the whole block including the start/end tags.
* sExpression : block expression, the inner contents position is marked by '*'. (ex. "[*]", "/\*\*/") \
The end tag is searched considering nested brackets and quoted strings.
* iPos : (optional) start position to search. (default : 0)
* Return : true if a block is found and deleted. If the end tag is not found, the string is not changed.
```lua
local s = String("value[3:0] data")
s:DeleteBlock("[*]")	-- "value data"
```

 
## String:MakeUpper
Function : @<code:lua>String:MakeUpper()@</code>

Converts all characters of the string to upper case.

 
## String:MakeLower
Function : @<code:lua>String:MakeLower()@</code>

Converts all characters of the string to lower case.

 
## String:MakeFullPath
Function : @<code:lua>String:MakeFullPath()@</code>

Converts the (relative) path in the string to an absolute path, based on the current working directory. \
Environment variable expressions('$(NAME)') in the path are expanded first. (see @<code:lua>String:DispatchEnvironment@</code>) \
If the string is empty or the path is invalid, the string is not changed.
```lua
local s = String("src/main.cpp")
s:MakeFullPath()	-- ex) "D:\Project\src\main.cpp"

s.s = "$(TESTDRIVE_PROFILE)common/bin"
s:MakeFullPath()	-- ex) "D:\Project\Profiles\common\bin"
```

 
## String:CheckFileExtension
Function : @<code:lua>int String:CheckFileExtension(sExtList)@</code>

Checks the file extension of the string (file name) against the extension list '@<b>sExtList@</b>'. \
The extension of the string is compared in lower case.
* sExtList : extension list separated by ' ', '.', ',' or ';' characters. (ex. "c;cpp;h")
* Return : 0-based index of the matched extension in the list, or -1 if not matched.
```lua
local s = String("image.PNG")
print(s:CheckFileExtension("jpg;png;bmp"))	-- 1
```

 
## String:GetEnvironment
Function : @<code:lua>bool String:GetEnvironment(sKey, bGlobal)@</code>

Reads an environment value into the string.
* sKey : environment key, in one of the formats below.
** "KEY" : reads the OS environment variable '@<b>KEY@</b>'.
** "KEY@APP" : reads the '@<b>KEY@</b>' value in the '@<b>[APP]@</b>' section of TestDrive's 'testdrive.ini' file. (Windows only)
** "KEY@APP@FILE" : reads the '@<b>KEY@</b>' value in the '@<b>[APP]@</b>' section of the specified ini file '@<b>FILE@</b>'. (Windows only)
* bGlobal : (optional) If true, the user environment variable stored in the system(Windows registry 'HKEY_CURRENT_USER\Environment') is read, instead of the environment of the current process. It is useful to get a value changed after the process started. (Windows only, only for "KEY" format, default : false)
* Return : true if the value exists. If not, the string is cleared and false is returned.
```lua
local sPath = String()
if sPath:GetEnvironment("TESTDRIVE_PROFILE") == false then
	error("TestDrive profile path is not found.")
end

local sPath = String()
sPath:GetEnvironment("PATH", true)		-- user's global 'PATH' environment variable
```

 
## String:SetEnvironment
Function : @<code:lua>String:SetEnvironment(sKey, bGlobal)@</code>

Writes the contents of the string as an environment value. \
The format of '@<b>sKey@</b>' is the same as @<code:lua>String:GetEnvironment@</code>.
* bGlobal : (optional) If false, the OS environment variable is set only for the current process (and its child processes). If true, the value is also stored as a user environment variable in the system(Windows registry 'HKEY_CURRENT_USER\Environment'), so it is kept after the process is terminated, and the change is notified to other applications. (Windows only, only for "KEY" format, default : false)
```lua
local s = String("1.0")
s:SetEnvironment("MY_VERSION")				-- OS environment variable (current process)
s:SetEnvironment("MY_VERSION", true)		-- user's global environment variable (permanent)
s:SetEnvironment("VERSION@MY_APP")			-- testdrive.ini
```

 
## String:DispatchEnvironment
Function : @<code:lua>String:DispatchEnvironment()@</code>

Replaces all environment variable expressions '$(NAME)' in the string with the value of @<code:lua>GetEnvironment("NAME")@</code>. \
White spaces around the name are ignored, and the expression is kept as it is if the environment variable is not existed. \
The "KEY@APP[@FILE]" format of @<code:lua>GetEnvironment@</code> can also be used as the name.
```lua
local s = String("$(TESTDRIVE_DIR)bin/$(UNDEFINED_VAR)")
s:DispatchEnvironment()		-- ex) "D:/Project/TestDrive/bin/$(UNDEFINED_VAR)"
```

 
## String:FormatDate
Function : @<code:lua>String:FormatDate(sFormat, iDayShift)@</code>

Sets the string with the current local date/time formatted by '@<b>sFormat@</b>'.
* sFormat : date/time format string of C '@<code>strftime@</code>' function. (ex. "%Y-%m-%d", "%B %d, %Y")
* iDayShift : day offset from today. (ex. -1 is yesterday, 1 is tomorrow, 0 is today)
```lua
local s = String()
s:FormatDate("%Y-%m-%d %H:%M:%S", 0)	-- ex) "2026-11-19 10:30:00"
s:FormatDate("%Y-%m-%d", -1)			-- yesterday
```

 
## String:ChangeCharset
Function : @<code:lua>bool String:ChangeCharset(sSrcCharset, sDstCharset)@</code>

Converts the character set of the string using iconv.
* sSrcCharset : source character set name. (ex. "EUC-KR", "UTF-8", "UTF-16LE")
* sDstCharset : destination character set name. ("//IGNORE" suffix can be used to skip unconvertible characters)
* Return : true if the conversion is done. (false if the character set is not supported) Invalid byte sequences in the source string are skipped.
```lua
s:ChangeCharset("EUC-KR", "UTF-8//IGNORE")
```

 
## String:ChangeCharsetToUTF8
Function : @<code:lua>bool String:ChangeCharsetToUTF8()@</code>

Converts the string from ANSI(EUC-KR) to UTF-8. \
If the string is already UTF-8, nothing is changed.
* Return : true if successful.

 
## String:ChangeCharsetToANSI
Function : @<code:lua>bool String:ChangeCharsetToANSI()@</code>

Converts the string from UTF-8 to ANSI(EUC-KR). \
If the string is not UTF-8, nothing is changed.
* Return : true if successful.

 
## String:insert
Function : @<code:lua>String:insert(iPos, sStr)@</code>

Inserts '@<b>sStr@</b>' at position '@<b>iPos@</b>' (0-based). \
If the insert position is before the current tokenize position, the tokenize position is moved together.
```lua
local s = String("Hello.")
s:insert(5, " world")	-- "Hello world."
```

 
## String:clear
Function : @<code:lua>String:clear()@</code>

Clears the string and resets the tokenize position to 0.

 
## String:find
Function : @<code:lua>int String:find(sStr, iPos)@</code>

Finds the first occurrence of '@<b>sStr@</b>' from position '@<b>iPos@</b>'.
* iPos : (optional) start position to search. (default : 0)
* Return : 0-based position of the found string, or -1 if not found.
```lua
local s = String("a.b.c")
print(s:find("."))		-- 1
print(s:find(".", 2))	-- 3
```

 
## String:rfind
Function : @<code:lua>int String:rfind(sStr)@</code>

Finds the last occurrence of '@<b>sStr@</b>'.
* Return : 0-based position of the found string, or -1 if not found.
```lua
print(String("a.b.c"):rfind("."))	-- 3
```

 
## String:at
Function : @<code:lua>string String:at(iPos)@</code>

Returns the character at position '@<b>iPos@</b>' (0-based) as a one-character Lua string. \
If '@<b>iPos@</b>' is out of range, a null character("\0") is returned.
```lua
print(String("abc"):at(1))	-- "b"
```

 
## String:erase
Function : @<code:lua>String:erase(iPos, iSize)@</code>

Deletes '@<b>iSize@</b>' characters from position '@<b>iPos@</b>' (0-based). \
If '@<b>iSize@</b>' is -1, all characters from '@<b>iPos@</b>' to the end are deleted.
```lua
local s = String("Hello world.")
s:erase(5, 6)		-- "Hello."
s:erase(2, -1)		-- "He"
```
