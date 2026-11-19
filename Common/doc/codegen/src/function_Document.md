# Document class

Document classes read and modify Microsoft Office Open XML documents (.docx, .xlsx) and XML files.
* @<b>DocNode@</b> : a XML node (based on pugixml's xml_node).
* @<b>DocXML@</b> : a XML document which can be loaded from or saved to a file or a string.
* @<b>DocFile@</b> : base class of office documents. An office document is a zip archive of XML files(entries).
* @<b>DocWord@</b> : Microsoft WORD(.docx) document. (derived from DocFile)
* @<b>DocExcel@</b> : Microsoft Excel(.xlsx) document. (derived from DocFile)
* @<b>DocExcelSheet@</b>, @<b>DocExcelStyle@</b>, @<b>DocExcelPos@</b> : Excel sheet, cell style and cell position.

:::Note
When a boolean argument is omitted in Lua, it is treated as false. Integer arguments can not be omitted.

 
## DocNode:path
Function : @<code:lua>string DocNode:path()@</code>

Returns the absolute path of the node from the document root. (ex. "/w:document/w:body/w:p")

 
## DocNode:Destroy
Function : @<code:lua>bool DocNode:Destroy(iCount)@</code>

Removes the node from its parent. After removing, this object points to the next sibling node.
* iCount : (optional) number of nodes to remove, including the following sibling nodes. (default : 1)
* Return : true if all nodes are removed. false if there is no more node to remove.
```lua
local node = body:child("w:p")
node:Destroy(2)		-- remove first 2 paragraphs
```

 
## DocNode:AddChildFromBuffer
Function : @<code:lua>DocNode:AddChildFromBuffer(sXML)@</code>

Parses the XML string '@<b>sXML@</b>' and appends the parsed nodes as the last children of the node.
```lua
body:AddChildFromBuffer("<w:p><w:r><w:t>Hello</w:t></w:r></w:p>")
```

 
## DocNode:AddChildAfterFromBuffer
Function : @<code:lua>DocNode:AddChildAfterFromBuffer(node, sXML)@</code>

Parses the XML string '@<b>sXML@</b>' and inserts the parsed nodes after the child node '@<b>node@</b>'.

 
## DocNode:AddChildBeforeFromBuffer
Function : @<code:lua>DocNode:AddChildBeforeFromBuffer(node, sXML)@</code>

Parses the XML string '@<b>sXML@</b>' and inserts the parsed nodes before the child node '@<b>node@</b>'.

 
## DocNode:append_child
Function : @<code:lua>DocNode DocNode:append_child(sName)@</code>

Creates a new element node '@<b>sName@</b>' as the last child, and returns it.

 
## DocNode:empty
Function : @<code:lua>bool DocNode:empty()@</code>

Returns true if the node is empty(null). Search functions return an empty node when nothing is found.
```lua
local node = body:child("w:tbl")
if node:empty() then
	LOGW("No table is found.")
end
```

 
## DocNode:prepend_child
Function : @<code:lua>DocNode DocNode:prepend_child(sName)@</code>

Creates a new element node '@<b>sName@</b>' as the first child, and returns it.

 
## DocNode:insert_child_after
Function : @<code:lua>DocNode DocNode:insert_child_after(sName, node)@</code>

Creates a new element node '@<b>sName@</b>' after the child node '@<b>node@</b>', and returns it.

 
## DocNode:insert_child_before
Function : @<code:lua>DocNode DocNode:insert_child_before(sName, node)@</code>

Creates a new element node '@<b>sName@</b>' before the child node '@<b>node@</b>', and returns it.

 
## DocNode:child
Function : @<code:lua>DocNode DocNode:child(sName)@</code>

Returns the first direct child node named '@<b>sName@</b>'. (empty node if not found)
```lua
local body = doc:GetNode("word/document.xml", false):child("w:document"):child("w:body")
```

 
## DocNode:child_in_depth
Function : @<code:lua>DocNode DocNode:child_in_depth(sName, sText)@</code>

Searches all descendant nodes (depth-first) for the first node named '@<b>sName@</b>'.
* sName : node name to search. A path separated by '/' can be used. (ex. "w:r/w:t")
* sText : (optional) If not nil, only the node whose text contains '@<b>sText@</b>' is matched.
* Return : the found node. (empty node if not found)
```lua
local pgSz = body:child_in_depth("w:pgSz", nil)
local node = body:child_in_depth("w:instrText", "BOOKMARK")
```

 
## DocNode:child_in_depth_by_attribute
Function : @<code:lua>DocNode DocNode:child_in_depth_by_attribute(sName, sAttribute, sValue)@</code>

Searches all descendant nodes (depth-first) for the first node named '@<b>sName@</b>' which has the attribute '@<b>sAttribute@</b>'.
* sValue : (optional) If not nil, the attribute value must be the same as '@<b>sValue@</b>'.
* Return : the found node. (empty node if not found)
```lua
local node = para:child_in_depth_by_attribute("w:pStyle", "w:val", "TOCHeading")
```

 
## DocNode:first_child
Function : @<code:lua>DocNode DocNode:first_child()@</code>

Returns the first child node. (empty node if no child)

 
## DocNode:last_child
Function : @<code:lua>DocNode DocNode:last_child()@</code>

Returns the last child node. (empty node if no child)

 
## DocNode:next_sibling
Function : @<code:lua>DocNode DocNode:next_sibling(sName)@</code>

Returns the next sibling node.
* sName : (optional) If specified, the next sibling node with the name is returned.
```lua
local para = body:child("w:p")
while para:empty() == false do
	print(para:children_text("w:t"))
	para = para:next_sibling("w:p")
end
```

 
## DocNode:previous_sibling
Function : @<code:lua>DocNode DocNode:previous_sibling(sName)@</code>

Returns the previous sibling node.
* sName : (optional) If specified, the previous sibling node with the name is returned.

 
## DocNode:parent
Function : @<code:lua>DocNode DocNode:parent(sName)@</code>

Returns the parent node.
* sName : (optional) If specified, the nearest ancestor node with the name is returned. (empty node if not found)
```lua
local tbl = cell:parent("w:tbl")	-- table node which includes the cell
```

 
## DocNode:root
Function : @<code:lua>DocNode DocNode:root()@</code>

Returns the root(document) node.

 
## DocNode:name
Function : @<code:lua>string DocNode:name()@</code>

Returns the name of the node. (ex. "w:p")

 
## DocNode:set_name
Function : @<code:lua>bool DocNode:set_name(sName)@</code>

Changes the name of the node.

 
## DocNode:text
Function : @<code:lua>string DocNode:text()@</code>

Returns the text(PCDATA) of the node.

 
## DocNode:child_by_attribute
Function : @<code:lua>DocNode DocNode:child_by_attribute(sName, sAttribute, sValue)@</code>

Returns the first direct child node whose attribute '@<b>sAttribute@</b>' is '@<b>sValue@</b>'.
* sName : child node name. If nil, any child node is matched. A path separated by '/' can be used to search nested children. (ex. "w:tr/w:tc")
* Return : the found node. (empty node if not found)
```lua
local style = styles:child_by_attribute("w:style", "w:styleId", "Heading1")
```

 
## DocNode:child_by_text
Function : @<code:lua>DocNode DocNode:child_by_text(sName, sSubName, sText)@</code>

Searches all descendant nodes named '@<b>sName@</b>', and returns the first node whose text is the same as '@<b>sText@</b>'.
* sSubName : The text is made by concatenating the texts of all descendant '@<b>sSubName@</b>' nodes. If "", the node's own text is used.
* Return : the found node. (empty node if not found)
```lua
local para = body:child_by_text("w:p", "w:t", "Introduction")
```

 
## DocNode:children_text
Function : @<code:lua>string DocNode:children_text(sName)@</code>

Returns the concatenated texts of all descendant nodes named '@<b>sName@</b>'.
```lua
print(para:children_text("w:t"))	-- whole text of the WORD paragraph
```

 
## DocNode:set_string
Function : @<code:lua>bool DocNode:set_string(sValue)@</code>

Sets the text of the node with a string.

 
## DocNode:set_int
Function : @<code:lua>bool DocNode:set_int(iValue)@</code>

Sets the text of the node with an integer value.

 
## DocNode:set_long
Function : @<code:lua>bool DocNode:set_long(iValue)@</code>

Sets the text of the node with a long integer value.

 
## DocNode:set_double
Function : @<code:lua>bool DocNode:set_double(fValue)@</code>

Sets the text of the node with a double precision real number.

 
## DocNode:set_float
Function : @<code:lua>bool DocNode:set_float(fValue)@</code>

Sets the text of the node with a single precision real number.

 
## DocNode:set_bool
Function : @<code:lua>bool DocNode:set_bool(bValue)@</code>

Sets the text of the node with a boolean value. ("true" or "false")

 
## DocNode:as_string
Function : @<code:lua>string DocNode:as_string()@</code>

Returns the text of the node as a string. (empty string if no text)

 
## DocNode:as_int
Function : @<code:lua>int DocNode:as_int()@</code>

Returns the text of the node as an integer. (0 if no text)

 
## DocNode:as_double
Function : @<code:lua>double DocNode:as_double()@</code>

Returns the text of the node as a real number. (0 if no text)

 
## DocNode:as_bool
Function : @<code:lua>bool DocNode:as_bool()@</code>

Returns the text of the node as a boolean. (true if the text starts with '1', 't', 'T', 'y' or 'Y')

 
## DocNode:as_xml
Function : @<code:lua>string DocNode:as_xml()@</code>

Returns the node and all its children as a XML string.

 
## DocNode:set_attribute
Function : @<code:lua>DocNode:set_attribute(sName, sValue)@</code>

Sets the value of the attribute '@<b>sName@</b>'. The attribute is created if not existed.
```lua
node:set_attribute("w:val", "center")
```

 
## DocNode:get_attribute
Function : @<code:lua>string DocNode:get_attribute(sName)@</code>

Returns the value of the attribute '@<b>sName@</b>'. (nil if not existed)

 
## DocXML:LoadFromFile
Function : @<code:lua>bool DocXML:LoadFromFile(sFileName)@</code>

Loads the XML file '@<b>sFileName@</b>'.
* Return : true if the file is loaded and parsed successfully.
```lua
local xml = DocXML()
if xml:LoadFromFile("config.xml") then
	local root = xml:Node()
	print(root:name())
end
```

 
## DocXML:LoadFromString
Function : @<code:lua>bool DocXML:LoadFromString(sXML)@</code>

Loads the XML document from the string '@<b>sXML@</b>'.
* Return : true if the string is parsed successfully.

 
## DocXML:SaveToFile
Function : @<code:lua>bool DocXML:SaveToFile(sFileName)@</code>

Saves the XML document to the file '@<b>sFileName@</b>'.
* Return : true if the file is saved.

 
## DocXML:SaveToString
Function : @<code:lua>string DocXML:SaveToString()@</code>

Returns the whole XML document as a string.

 
## DocXML:Node
Function : @<code:lua>DocNode DocXML:Node(sName)@</code>

Returns the top-level node of the document.
* sName : (optional) If specified, the top-level node with the name is returned. Otherwise the first top-level node is returned.

 
## DocXML:Reset
Function : @<code:lua>DocXML:Reset()@</code>

Removes all nodes and makes an empty document.

 
## DocFile:Open
Function : @<code:lua>bool DocFile:Open(sFileName)@</code>

Opens the office document file '@<b>sFileName@</b>'.
* Return : true if the file is opened.

 
## DocFile:Save
Function : @<code:lua>bool DocFile:Save(sFileName)@</code>

Saves the document with all modifications.
* sFileName : (optional) file name to save. If omitted or the same as the opened file, the original file is overwritten and the document is closed.
* Return : true if saved successfully.

 
## DocFile:Close
Function : @<code:lua>DocFile:Close()@</code>

Closes the document. Unsaved modifications are discarded.

 
## DocFile:IsOpen
Function : @<code:lua>bool DocFile:IsOpen()@</code>

Returns true if the document is opened.

 
## DocFile:FileName
Function : @<code:lua>string DocFile:FileName()@</code>

Returns the file name of the opened document.

 
## DocFile:ReplaceFile
Function : @<code:lua>bool DocFile:ReplaceFile(sEntryName, sFileName, sNewEntryName)@</code>

Replaces the entry '@<b>sEntryName@</b>' in the document with the external file '@<b>sFileName@</b>' when the document is saved.
* sEntryName : entry path in the document. (ex. "word/media/image1.png")
* sFileName : external file path. It must exist.
* sNewEntryName : (optional) new entry path, if the entry name is changed.
* Return : true if the replacement is reserved. false if the file is not existed or the entry is already reserved.

 
## DocFile:DeleteFile
Function : @<code:lua>bool DocFile:DeleteFile(sEntryName)@</code>

Deletes the entry '@<b>sEntryName@</b>' from the document when the document is saved.
* Return : true if the deletion is reserved.

 
## DocFile:GetNode
Function : @<code:lua>DocNode DocFile:GetNode(sEntryName, bForceToCreate)@</code>

Returns the document node of the XML entry '@<b>sEntryName@</b>'. The modifications on the node are written when the document is saved.
* sEntryName : XML entry path in the document. (ex. "word/document.xml", "xl/styles.xml")
* bForceToCreate : If true, a new XML entry is created when it does not exist.
:::Caution
The entry must exist unless '@<b>bForceToCreate@</b>' is true.

 
## DocWord:Open
Function : @<code:lua>bool DocWord:Open(sFileName)@</code>

Opens the WORD(.docx) document '@<b>sFileName@</b>'.
```lua
local doc = DocWord()
if doc:Open("template.docx") then
	doc:SetProperty("Document_Name", "UserGuide")
	doc:ReplaceImage("logo", "media/new_logo.png")
	doc:Save("output.docx")
end
```

 
## DocWord:ReplaceImage
Function : @<code:lua>bool DocWord:ReplaceImage(sDescription, sFileName)@</code>

Replaces the image or OLE object in the document body with the file '@<b>sFileName@</b>'. \
The target is found by its alternative text(description) '@<b>sDescription@</b>'.
* sFileName : new image file. (png, jpeg, bmp, gif, tiff) For an OLE object(ex. embedded Excel/Visio), a file of the same type is used, and an .emf file replaces its preview image.
* Return : true if replaced.

 
## DocWord:ReplaceSubDocument
Function : @<code:lua>bool DocWord:ReplaceSubDocument(sPrevName, sFileName)@</code>

Changes the linked sub-document whose file name(without path and extension) is '@<b>sPrevName@</b>' to the file '@<b>sFileName@</b>'.

 
## DocWord:SetProperty
Function : @<code:lua>bool DocWord:SetProperty(sName, sValue)@</code>

Sets the custom document property '@<b>sName@</b>'. The property is created if not existed. \
Custom properties can be displayed in the document with the 'DOCPROPERTY' field.

 
## DocWord:AddMedia
Function : @<code:lua>string DocWord:AddMedia(sFileName)@</code>

Adds the image file '@<b>sFileName@</b>' to the document.
* Return : relationship ID(ex. "rId10") of the added image to be referred in the document XML. ("" on failure)

 
## DocWord:AddFont
Function : @<code:lua>bool DocWord:AddFont(sFileName, sFontName, sKey, bFixed)@</code>

Embeds the obfuscated font file '@<b>sFileName@</b>' (.odttf only) to the document.
* sFontName : font name.
* sKey : font key GUID string used for the obfuscation. (ex. "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}")
* bFixed : true for fixed-pitch font.
* Return : true if embedded.

 
## DocWord:AddSubDocument
Function : @<code:lua>string DocWord:AddSubDocument(sFileName)@</code>

Adds the sub-document file '@<b>sFileName@</b>' link to the document.
* Return : relationship ID of the added sub-document. ("" on failure)

 
## DocWord:AddHyperlink
Function : @<code:lua>string DocWord:AddHyperlink(sURL)@</code>

Adds the hyperlink '@<b>sURL@</b>' to the document relationships.
* Return : relationship ID of the added hyperlink. ("" on failure)

 
## DocExcelPos class
Constructor : @<code:lua>DocExcelPos()@</code>, @<code:lua>DocExcelPos(sPos)@</code>, @<code:lua>DocExcelPos(x, y)@</code>, @<code:lua>DocExcelPos(sheet)@</code>

Cell position object. '@<b>x@</b>', '@<b>y@</b>' are 0-based column/row index. (ex. "A1" is x=0, y=0)
* @<code:lua>DocExcelPos.s@</code> : (property) position as a string. (ex. "B3")
* @<code:lua>DocExcelPos.x@</code>, @<code:lua>DocExcelPos.y@</code> : (property) 0-based column/row index.
* @<code:lua>string DocExcelPos:Relative(dx, dy)@</code> : returns the position string moved by (dx, dy).
```lua
local pos = DocExcelPos("B3")
print(pos.x, pos.y)				-- 1	2
print(pos:Relative(1, 1))		-- "C4"
```

 
## DocExcelStyle:ID
Function : @<code:lua>int DocExcelStyle:ID()@</code>

Returns the cell style index.

 
## DocExcelStyle:AlignmentHorizontal
Function : @<code:lua>string DocExcelStyle:AlignmentHorizontal()@</code>

Returns the horizontal alignment of the style. (ex. "left", "center", "right", or "" if not specified)

 
## DocExcelStyle:BackgroundColor
Function : @<code:lua>string DocExcelStyle:BackgroundColor()@</code>

Returns the background color of the style as "RRGGBB" hexadecimal string. Theme colors are also converted. ("" if no background)

 
## DocExcelStyle:TextRotation
Function : @<code:lua>int DocExcelStyle:TextRotation()@</code>

Returns the text rotation angle of the style. (0 if not rotated)

 
## DocExcelSheet:GetPane
Function : @<code:lua>string DocExcelSheet:GetPane()@</code>

Returns the top-left cell position of the frozen pane. (ex. "B2", or "" if no pane)

 
## DocExcelSheet:GetPanePosX
Function : @<code:lua>int DocExcelSheet:GetPanePosX()@</code>

Returns the column index of the frozen pane position.

 
## DocExcelSheet:GetPanePosY
Function : @<code:lua>int DocExcelSheet:GetPanePosY()@</code>

Returns the row index of the frozen pane position.

 
## DocExcelSheet:SetPosition
Function : @<code:lua>DocExcelSheet:SetPosition(sPos)@</code>

Sets the base(origin) cell position with a string. (ex. "A1") \
The next @<code:lua>GetRow()@</code> moves to the row of the position, and @<code:lua>GetColumn()@</code> moves to the column of the position.
```lua
local xls = DocExcel()
if xls:Open("data.xlsx") then
	local sheet = xls:GetSheet("Sheet1")
	sheet:SetPosition("A2")
	while sheet:GetRow() do				-- for each row from row 2
		local t = {}
		while sheet:GetColumn() do		-- for each column until an empty cell
			t[#t + 1] = sheet:GetValue()
		end
		print(table.concat(t, ", "))
	end
end
```

 
## DocExcelSheet:SetPos
Function : @<code:lua>DocExcelSheet:SetPos(x, y)@</code>

Same as @<code:lua>SetPosition@</code>, with 0-based column/row index. A negative value keeps the previous index.

 
## DocExcelSheet:GetPosition
Function : @<code:lua>string DocExcelSheet:GetPosition()@</code>

Returns the current cell position as a string. (ex. "C5")

 
## DocExcelSheet:GetPos
Function : @<code:lua>DocExcelPos DocExcelSheet:GetPos()@</code>

Returns the current cell position as a DocExcelPos object.

 
## DocExcelSheet:GetRow
Function : @<code:lua>bool DocExcelSheet:GetRow(bAutoCreate)@</code>

Moves to the next row. (The first call after setting the position moves to the base row.) The column position is reset to the base column.
* bAutoCreate : If true, the row is created when it does not exist.
* Return : true if the row exists.

 
## DocExcelSheet:GetColumn
Function : @<code:lua>bool DocExcelSheet:GetColumn(bAutoCreate)@</code>

Moves to the next cell in the current row. (The first call after @<code:lua>GetRow()@</code> moves to the base column.) \
The position moves forward even if the cell does not exist.
* bAutoCreate : If true, the cell is created when it does not exist.
* Return : true if the cell exists.

 
## DocExcelSheet:GetValue
Function : @<code:lua>string DocExcelSheet:GetValue(bUseMergedData, bIgnoreFormat)@</code>

Returns the value of the current cell as a string.
* bUseMergedData : If true and the cell is a part of merged cells, the value of the top-left cell of the merged cells is returned.
* bIgnoreFormat : If true, the raw value is returned without applying the cell's number format.
* Return : cell value string. ("" if empty)
:::Note
If the document is opened with @<code:lua>DocExcel:Open(sFileName, true)@</code>, font styles of the cell(color, bold, italic, underline, superscript/subscript, strike) are converted to docgen paragraph expressions.

 
## DocExcelSheet:GetLatestValueColor
Function : @<code:lua>string DocExcelSheet:GetLatestValueColor()@</code>

Returns the text color specified by the number format(ex. "[Red]") of the latest @<code:lua>GetValue()@</code>. ("" if not specified)

 
## DocExcelSheet:GetLatestValueType
Function : @<code:lua>string DocExcelSheet:GetLatestValueType()@</code>

Returns the value type of the latest @<code:lua>GetValue()@</code>. ("string", "boolean", "value" or "nil")

 
## DocExcelSheet:GetColumnWidth
Function : @<code:lua>double DocExcelSheet:GetColumnWidth()@</code>

Returns the width of the current column. (default width is 8.38)

 
## DocExcelSheet:IsMergedCell
Function : @<code:lua>bool DocExcelSheet:IsMergedCell()@</code>

Returns true if the current cell is a part of merged cells.

 
## DocExcelSheet:GetMergeCellPos
Function : @<code:lua>string DocExcelSheet:GetMergeCellPos()@</code>

Returns the merge information of the current cell as "dx,dy,width,height" string. ("" if not merged)
* dx, dy : offset of the current cell from the top-left cell of the merged cells.
* width, height : size of the merged cells.

 
## DocExcelSheet:GetStyle
Function : @<code:lua>DocExcelStyle DocExcelSheet:GetStyle()@</code>

Returns the style object of the current cell.

 
## DocExcelSheet:GetNumberFormat
Function : @<code:lua>string DocExcelSheet:GetNumberFormat()@</code>

Returns the number format code of the current cell. (ex. "0.00%", or "" if not applied)

 
## DocExcelSheet:SetString
Function : @<code:lua>bool DocExcelSheet:SetString(sValue)@</code>

Sets the current cell with a string value.
* Return : true if successful. false if there is no current cell.
:::Note
To write to a new cell, create the row and the cell with @<code:lua>GetRow(true)@</code> and @<code:lua>GetColumn(true)@</code>.
```lua
sheet:SetPosition("A1")
sheet:GetRow(true)
sheet:GetColumn(true)	sheet:SetString("Name")
sheet:GetColumn(true)	sheet:SetInt(100)
sheet:GetColumn(true)	sheet:SetFunction("B1*2")
```

 
## DocExcelSheet:SetInt
Function : @<code:lua>bool DocExcelSheet:SetInt(iValue)@</code>

Sets the current cell with an integer value.

 
## DocExcelSheet:SetDouble
Function : @<code:lua>bool DocExcelSheet:SetDouble(fValue)@</code>

Sets the current cell with a real number value.

 
## DocExcelSheet:SetFunction
Function : @<code:lua>bool DocExcelSheet:SetFunction(sFormula)@</code>

Sets the current cell with a formula, without the leading '='. (ex. "SUM(A1:A10)") The value is calculated when the file is opened in Excel.

 
## DocExcelSheet:SetPane
Function : @<code:lua>DocExcelSheet:SetPane(sPos)@</code>

Freezes panes at the cell position '@<b>sPos@</b>'. (ex. "B2" freezes the first row and column) If nil, the pane is removed.

 
## DocExcelSheet:SetStyle
Function : @<code:lua>bool DocExcelSheet:SetStyle(iCellStyle)@</code>

Applies the cell style index '@<b>iCellStyle@</b>' (created by @<code:lua>DocExcel:StyleCell@</code>) to the current cell.

 
## DocExcelSheet:SetColumnWidth
Function : @<code:lua>bool DocExcelSheet:SetColumnWidth(fWidth, bBestFit)@</code>

Sets the width of the current column.
* fWidth : column width.
* bBestFit : true to mark as best-fit width.

 
## DocExcelSheet:SetProtection
Function : @<code:lua>DocExcelSheet:SetProtection(sHash, sSalt, sExceptionRanges)@</code>

Protects the sheet with a password. (SHA-512, spin count 100000)
* sHash, sSalt : base64 encoded password hash and salt. If nil, the protection is removed.
* sExceptionRanges : (optional) editable cell ranges list separated by ' ', ',' or ';'. (ex. "A1:B10, D2")

 
## DocExcelSheet:SetTabColor
Function : @<code:lua>DocExcelSheet:SetTabColor(dwColorRGB)@</code>

Sets the sheet tab color. (ex. 0xFF0000 is red)

 
## DocExcelSheet:SetConditionalFormatting
Function : @<code:lua>DocExcelSheet:SetConditionalFormatting(sFormula, iStyleFormat)@</code>

Sets a conditional formatting on the current cell. When the formula '@<b>sFormula@</b>' is true, \
the differential format '@<b>iStyleFormat@</b>' (created by @<code:lua>DocExcel:StyleFormat@</code>) is applied.
```lua
local fmt = xls:StyleFormat("fontColor=FFFF0000")
sheet:SetConditionalFormatting("B1<0", fmt)
```

 
## DocExcelSheet:Parent
Function : @<code:lua>DocExcel DocExcelSheet:Parent()@</code>

Returns the DocExcel object which owns the sheet.

 
## DocExcelSheet:MergeCells
Function : @<code:lua>bool DocExcelSheet:MergeCells(sBegin, sEnd)@</code>

Merges the cells from '@<b>sBegin@</b>' to '@<b>sEnd@</b>'. (ex. "A1", "C1")

 
## DocExcelSheet:HideColumn
Function : @<code:lua>bool DocExcelSheet:HideColumn(bHide)@</code>

Hides(true) or shows(false) the current column.

 
## DocExcelSheet:Hide
Function : @<code:lua>DocExcelSheet:Hide(bHide)@</code>

Hides(true) or shows(false) the sheet.

 
## DocExcelSheet.name
Property : @<code:lua>DocExcelSheet.name@</code>

Get or set(rename) the sheet name.

 
## DocExcel:Open
Function : @<code:lua>bool DocExcel:Open(sFileName, bUseDocGenStyle)@</code>

Opens the Excel(.xlsx) document '@<b>sFileName@</b>'.
* sFileName : file name to open. If nil or "", a new empty document is created from the default template. (Specify the file name on @<code:lua>Save@</code>)
* bUseDocGenStyle : If true, @<code:lua>GetValue()@</code> returns font styles as docgen paragraph expressions.
```lua
local xls = DocExcel()
xls:Open()						-- new document
local sheet = xls:CreateSheet("Result")
...
xls:Save("result.xlsx")
```

 
## DocExcel:GetSheetCount
Function : @<code:lua>int DocExcel:GetSheetCount()@</code>

Returns the number of sheets.

 
## DocExcel:GetSheet
Function : @<code:lua>DocExcelSheet DocExcel:GetSheet(sName)@</code>

Returns the sheet named '@<b>sName@</b>'. (nil if not found)

 
## DocExcel:GetSheetByIndex
Function : @<code:lua>DocExcelSheet DocExcel:GetSheetByIndex(iIndex)@</code>

Returns the sheet by 0-based index. (nil if out of range)
:::Note
The index order is the alphabetical order of the sheet names, not the tab order in Excel.

 
## DocExcel:GetStyleByIndex
Function : @<code:lua>DocExcelStyle DocExcel:GetStyleByIndex(iIndex)@</code>

Returns the cell style object of the style index '@<b>iIndex@</b>'. (nil if out of range)

 
## DocExcel:CreateSheet
Function : @<code:lua>DocExcelSheet DocExcel:CreateSheet(sName)@</code>

Creates a new empty sheet named '@<b>sName@</b>'. If "" is given, the name is set automatically. (ex. "Sheet2")

 
## DocExcel:DeleteSheet
Function : @<code:lua>DocExcel:DeleteSheet(sheet)@</code>

Deletes the sheet object '@<b>sheet@</b>' from the document.
:::Caution
This function is experimental and may not work properly.

 
## DocExcel:StyleFont
Function : @<code:lua>int DocExcel:StyleFont(sFontName, iSize, bBold, bItalic, dwColorARGB)@</code>

Finds or creates a font style, and returns the font index for @<code:lua>StyleCell@</code>.
* sFontName : font name. If "", the default font is used.
* iSize : font size. If 0, the default size is used.
* bBold, bItalic : bold/italic style.
* dwColorARGB : font color in 0xAARRGGBB format. If 0, the default(theme) color is used.
```lua
local font = xls:StyleFont("Arial", 11, true, false, 0xFFFF0000)	-- bold red
```

 
## DocExcel:StyleFill
Function : @<code:lua>int DocExcel:StyleFill(dwColorARGB)@</code>

Finds or creates a solid fill style with the color '@<b>dwColorARGB@</b>'(0xAARRGGBB), and returns the fill index for @<code:lua>StyleCell@</code>.

 
## DocExcel:StyleBorder
Function : @<code:lua>int DocExcel:StyleBorder(sBorderStyle)@</code>

Finds or creates a border style, and returns the border index for @<code:lua>StyleCell@</code>. (0 if "" is given, -1 on error)
* sBorderStyle : list of "target=style" separated by ',' or ';'.
** target : 'left', 'right', 'top', 'bottom', 'all', 'diagonal_up', 'diagonal_down', 'diagonal_all'
** style : Excel border style name. (ex. 'thin', 'medium', 'thick', 'dashed', 'dotted', 'double', 'hair')
```lua
local border = xls:StyleBorder("all=thin, bottom=double")
```

 
## DocExcel:StyleNumberFormat
Function : @<code:lua>int DocExcel:StyleNumberFormat(sFormat)@</code>

Finds or creates a number format code '@<b>sFormat@</b>' (ex. "0.00", "yyyy-mm-dd"), and returns the number format ID for @<code:lua>StyleCell@</code>. \
Excel's built-in formats are used if matched. (0 if nil or "")

 
## DocExcel:StyleCell
Function : @<code:lua>int DocExcel:StyleCell(iFont, iFill, iBorder, iNumberFormat, sAlignment)@</code>

Finds or creates a cell style with the given style indexes, and returns the cell style index for @<code:lua>DocExcelSheet:SetStyle@</code>.
* iFont, iFill, iBorder, iNumberFormat : indexes from @<code:lua>StyleFont@</code>, @<code:lua>StyleFill@</code>, @<code:lua>StyleBorder@</code>, @<code:lua>StyleNumberFormat@</code>. 0 means default.
* sAlignment : alignment list separated by ',' or ';'. (ex. "horizontal=center, vertical=top") 'horizontal' is one of 'left', 'center', 'right', and 'vertical' is one of 'top', 'center', 'bottom'. When alignment is specified, text wrapping is also enabled. Use "" for no alignment.
```lua
local style = xls:StyleCell(xls:StyleFont("", 0, true, false, 0), xls:StyleFill(0xFFFFFF00), xls:StyleBorder("all=thin"), 0, "horizontal=center")
sheet:SetStyle(style)
```

 
## DocExcel:StyleFormat
Function : @<code:lua>int DocExcel:StyleFormat(sFormat)@</code>

Finds or creates a differential format for conditional formatting, and returns the index for @<code:lua>DocExcelSheet:SetConditionalFormatting@</code>. (-1 on error)
* sFormat : list of "target=color" separated by ',' or ';'. 'target' is 'fontColor' or 'bgColor', and 'color' is ARGB hexadecimal string. (ex. "fontColor=FFFF0000, bgColor=FFFFFF00")
