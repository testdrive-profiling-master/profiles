# ArgTable class

'@<b>ArgTable@</b>' is a command line argument parser (based on argtable3) for the arguments passed to the Lua script. \
The arguments written after the Lua file name are parsed. (ex. @<code>codegen script.lua -v --count=3 input.txt@</code>) \
A '--help' option is added automatically.

```lua
local Arg = ArgTable("My tool description. v1.0")

Arg:AddOption		("verbose", "v", "verbose", "Show detail messages")
Arg:AddOptionInt	("count", 1, "c", "count", "number", "Repeat count")
Arg:AddOptionString	("mode", "fast", "m", "mode", "mode_name", "Running mode")
Arg:AddRemark		(nil, "'fast' or 'slow'")
Arg:AddOptionFile	("in_file", nil, nil, nil, "input_file", "Input file")

if (Arg:DoParse() == false) then
	return
end

local bVerbose	= Arg:GetOption("verbose")
local iCount	= Arg:GetOptionInt("count")
local sMode		= Arg:GetOptionString("mode")
local sInFile	= Arg:GetOptionFile("in_file", 0)
```
 
@<b>[Console]@</b>
```bash
> codegen my_tool.lua --help

My tool description. v1.0
Usage: my_tool.lua  [--help] [-v|--verbose] [-c|--count=number] [-m|--mode=mode_name] input_file

      --help                display this help and exit
  -v, --verbose             Show detail messages
  -c, --count=number        Repeat count
  -m, --mode=mode_name      Running mode
                            'fast' or 'slow'
  input_file                Input file
```
:::Note
In the functions below, '@<b>sOptShort@</b>' is a short option character (ex. "v" for '-v'), and '@<b>sOptLong@</b>' is a long option name (ex. "verbose" for '--verbose'). \
If both are nil, the argument becomes a positional argument (without option prefix). \
Options are displayed in the help message in the order they are added.

 
## ArgTable:DoParse
Function : @<code:lua>bool ArgTable:DoParse()@</code>

Parses the command line arguments passed to the Lua script with the added options. \
If the parsing fails, the error message is displayed. \
If no argument is given or '--help' option is used, the help message is displayed.
* Return : true if the arguments are parsed successfully. false on error or help display, then the script should be terminated.

 
## ArgTable:AddOption
Function : @<code:lua>ArgTable:AddOption(sName, sOptShort, sOptLong, sGlossary)@</code>

Adds a flag option without value. (ex. '-v', '--verbose')
* sName : option name to retrieve the value with @<code:lua>GetOption@</code>.
* sOptShort, sOptLong : short/long option name.
* sGlossary : description of the option in the help message.

 
## ArgTable:AddOptionInt
Function : @<code:lua>ArgTable:AddOptionInt(sName, iDefault, sOptShort, sOptLong, sDataType, sGlossary)@</code>

Adds an optional integer value option. (ex. '-c 3', '--count=3')
* sName : option name to retrieve the value with @<code:lua>GetOptionInt@</code>.
* iDefault : default value when the option is not given.
* sOptShort, sOptLong : short/long option name.
* sDataType : value name displayed in the help message. (ex. "number")
* sGlossary : description of the option in the help message.

 
## ArgTable:AddOptionDouble
Function : @<code:lua>ArgTable:AddOptionDouble(sName, fDefault, sOptShort, sOptLong, sDataType, sGlossary)@</code>

Adds an optional real number value option. Parameters are the same as @<code:lua>AddOptionInt@</code>.
:::Note
The default value '@<b>fDefault@</b>' is converted to an integer. Use an integer default value.

 
## ArgTable:AddOptionString
Function : @<code:lua>ArgTable:AddOptionString(sName, sDefault, sOptShort, sOptLong, sDataType, sGlossary)@</code>

Adds a string value option.
* sName : option name to retrieve the value with @<code:lua>GetOptionString@</code>.
* sDefault : default value when the option is not given.
* sOptShort, sOptLong : short/long option name.
* sDataType : value name displayed in the help message.
* sGlossary : description of the option in the help message.
:::Note
If '@<b>sDefault@</b>', '@<b>sOptShort@</b>' and '@<b>sOptLong@</b>' are all nil, it becomes a @<b>mandatory@</b> positional argument.

 
## ArgTable:AddOptionFile
Function : @<code:lua>ArgTable:AddOptionFile(sName, sDefault, sOptShort, sOptLong, sDataType, sGlossary)@</code>

Adds a file path option. Parameters are the same as @<code:lua>AddOptionString@</code>.
:::Note
If '@<b>sDefault@</b>', '@<b>sOptShort@</b>' and '@<b>sOptLong@</b>' are all nil, it becomes a @<b>mandatory@</b> positional argument. \
Set '@<b>sDefault@</b>' to "" to make an optional positional argument.

 
## ArgTable:AddOptionFiles
Function : @<code:lua>ArgTable:AddOptionFiles(sName, sOptShort, sOptLong, sDataType, sGlossary)@</code>

Adds a multiple file paths option. Each file path can be retrieved by @<code:lua>GetOptionFile(sName, iIndex)@</code>. \
If both '@<b>sOptShort@</b>' and '@<b>sOptLong@</b>' are nil, at least one file must be given as positional arguments.
```lua
Arg:AddOptionFiles("files", nil, nil, "files", "Input files")
...
local i = 0
while Arg:GetOptionFile("files", i) do
	print(Arg:GetOptionFile("files", i))
	i = i + 1
end
```

 
## ArgTable:AddRemark
Function : @<code:lua>ArgTable:AddRemark(sDataType, sGlossary)@</code>

Adds an additional description line to the help message, below the previously added option.
* sDataType : text in the option column. (usually nil)
* sGlossary : description text.

 
## ArgTable:GetOption
Function : @<code:lua>bool ArgTable:GetOption(sName)@</code>

Returns true if the flag option '@<b>sName@</b>' (added by @<code:lua>AddOption@</code>) is given.

 
## ArgTable:GetOptionInt
Function : @<code:lua>int ArgTable:GetOptionInt(sName)@</code>

Returns the value of the integer option '@<b>sName@</b>'. If not given, the default value is returned. (-1 if '@<b>sName@</b>' is not an integer option)

 
## ArgTable:GetOptionDouble
Function : @<code:lua>double ArgTable:GetOptionDouble(sName)@</code>

Returns the value of the real number option '@<b>sName@</b>'. If not given, the default value is returned. (-1 if '@<b>sName@</b>' is not a real number option)

 
## ArgTable:GetOptionString
Function : @<code:lua>string ArgTable:GetOptionString(sName)@</code>

Returns the value of the string option '@<b>sName@</b>'. If not given, the default value is returned. (nil if there is no value)

 
## ArgTable:GetOptionFile
Function : @<code:lua>string ArgTable:GetOptionFile(sName, iIndex)@</code>

Returns the file path of the file option '@<b>sName@</b>'.
* iIndex : 0-based index of the file path. Use 0 for a single file option, and 0 ~ (N-1) for multiple file paths option(@<code:lua>AddOptionFiles@</code>).
* Return : file path. If not given, the default value is returned. (nil if there is no value)
