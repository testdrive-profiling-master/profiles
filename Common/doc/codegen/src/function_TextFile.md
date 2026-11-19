# TextFile class

'@<b>TextFile@</b>' is a simple text file reader/writer class. \
A file is opened either for reading(@<code:lua>Open@</code>) or for writing(@<code:lua>Create@</code>), not both.

```lua
-- write
local f = TextFile()
if f:Create("output.txt") then
	f:Put("Hello world.\n")
	f:Close()
end

-- read line by line
if f:Open("output.txt") then
	while f:IsEOF() == false do
		local sLine = f:Get(true)
		if sLine == nil then break end
		print(f:LineNumber() .. " : " .. sLine)
	end
	f:Close()
end
```

 
## TextFile:Open
Function : @<code:lua>bool TextFile:Open(sFileName)@</code>

Opens the text file '@<b>sFileName@</b>' for reading. \
If another file is already opened, it is closed first, and the line number is reset to 0.
* Return : true if the file is opened successfully.

 
## TextFile:Create
Function : @<code:lua>bool TextFile:Create(sFileName)@</code>

Creates(or overwrites) the text file '@<b>sFileName@</b>' for writing. \
If another file is already opened, it is closed first.
* Return : true if the file is created successfully.

 
## TextFile:Close
Function : @<code:lua>TextFile:Close()@</code>

Closes the opened file. The file is also closed automatically when the object is released.

 
## TextFile:Put
Function : @<code:lua>TextFile:Put(sStr)@</code>

Writes '@<b>sStr@</b>' to the file. No new-line character is appended automatically. \
It does nothing if the file is not opened by @<code:lua>Create@</code>.
```lua
f:Put(string.format("value = %d\n", 10))
```

 
## TextFile:Get
Function : @<code:lua>string TextFile:Get(bUseComment)@</code>

Reads one line from the file. The returned string includes the new-line character at the end.
* bUseComment : (optional) If true, C/C++ style comments('//' and '/* ... */', including multi-line comments) are removed, the trailing new-line characters are trimmed, and lines which become empty after removing comments are skipped. (default : false)
* Return : read line string, or nil if there is no more line to read.

 
## TextFile:GetAll
Function : @<code:lua>string TextFile:GetAll(bUseComment)@</code>

Reads all remaining contents of the file and returns it as a string.
* bUseComment : (optional) reserved. (default : false)
* Return : the whole remaining text.
```lua
local f = TextFile()
if f:Open("main.lua") then
	local sContents = f:GetAll()
	f:Close()
end
```

 
## TextFile:LineNumber
Function : @<code:lua>int TextFile:LineNumber()@</code>

Returns the line number of the latest line read by @<code:lua>Get@</code> (1-based). It is 0 right after the file is opened.

 
## TextFile:IsOpen
Function : @<code:lua>bool TextFile:IsOpen()@</code>

Returns true if a file is currently opened.

 
## TextFile:IsEOF
Function : @<code:lua>bool TextFile:IsEOF()@</code>

Returns true if the end of the file is reached, or the file is not opened.
