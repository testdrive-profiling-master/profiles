# HTML paser/element class

'@<b>HtmlParser@</b>' parses a HTML document from a file or a string, and '@<b>HtmlElement@</b>' holds a list of the found HTML elements. \
An HtmlElement object works like a cursor over the element list, and most functions operate on the current element.

```lua
local html = HtmlParser()

if html:Open("index.html") then
	local links = html:GetElementByTagName("a")

	if links:IsEmpty() == false then
		repeat
			print(links:text() .. " -> " .. links:Attribute("href"))
		until links:Next()		-- returns true when there is no more element
	end
end
```

 
## HtmlParser:Open
Function : @<code:lua>bool HtmlParser:Open(sFileName)@</code>

Reads the HTML file '@<b>sFileName@</b>' and parses it.
* Return : true if the file is read and parsed.

 
## HtmlParser:Parse
Function : @<code:lua>HtmlParser:Parse(sText)@</code>

Parses the HTML string '@<b>sText@</b>'.
```lua
local html = HtmlParser()
html:Parse("<div id='main'><p class='msg'>Hello</p></div>")
print(html:GetElementById("main"):text())	-- "Hello"
```

 
## HtmlParser:html
Function : @<code:lua>string HtmlParser:html()@</code>

Returns the whole parsed document as a HTML string.
:::Note
A document must be parsed by @<code:lua>Open@</code> or @<code:lua>Parse@</code> before calling this function.

 
## HtmlParser:GetElementByClassName
Function : @<code:lua>HtmlElement HtmlParser:GetElementByClassName(sClassName)@</code>

Searches all elements whose 'class' attribute includes '@<b>sClassName@</b>' in the whole document.
* Return : HtmlElement object with the found elements. (nil if no document is parsed)

 
## HtmlParser:SelectElement
Function : @<code:lua>HtmlElement HtmlParser:SelectElement(sRule)@</code>

Searches elements with a XPath-like rule string '@<b>sRule@</b>'.
* sRule : search rule. Each step starts with '/', and '//' means any descendant.
** /tag : child element with the tag name.
** /tag[@attr] : element which has the 'attr' attribute.
** /tag[@attr='value'] : element whose 'attr' attribute is 'value'. (For 'class' attribute, it is matched when one of the class names is 'value'.)
** /tag[@attr!='value'] : element whose 'attr' attribute is not 'value'.
** /tag[!@attr] : element which does not have the 'attr' attribute.
* Return : HtmlElement object with the found elements. (nil if no document is parsed)
```lua
local items = html:SelectElement("/html/body/div[@class='item']")
local links = html:SelectElement("//a[@href]")
```

 
## HtmlParser:GetElementById
Function : @<code:lua>HtmlElement HtmlParser:GetElementById(sID)@</code>

Searches the element whose 'id' attribute is '@<b>sID@</b>'.
* Return : HtmlElement object with the found element. (It is empty if not found, nil if no document is parsed)

 
## HtmlParser:GetElementByTagName
Function : @<code:lua>HtmlElement HtmlParser:GetElementByTagName(sTagName)@</code>

Searches all elements with the tag name '@<b>sTagName@</b>' in the whole document.
* Return : HtmlElement object with the found elements. (nil if no document is parsed)

 
## HtmlElement:IsEmpty
Function : @<code:lua>bool HtmlElement:IsEmpty()@</code>

Returns true if there is no element at the current position (the list is empty, or the position is out of range).

 
## HtmlElement:Size
Function : @<code:lua>int HtmlElement:Size()@</code>

Returns the number of elements in the list.

 
## HtmlElement:Head
Function : @<code:lua>bool HtmlElement:Head()@</code>

Moves the current position to the first element.
* Return : true if there is no element at the new position. (same as @<code:lua>IsEmpty()@</code>)

 
## HtmlElement:Tail
Function : @<code:lua>bool HtmlElement:Tail()@</code>

Moves the current position to the last element.
* Return : true if there is no element at the new position. (same as @<code:lua>IsEmpty()@</code>)

 
## HtmlElement:Next
Function : @<code:lua>bool HtmlElement:Next()@</code>

Moves the current position to the next element.
* Return : true if there is no more element. (same as @<code:lua>IsEmpty()@</code>)

 
## HtmlElement:Previous
Function : @<code:lua>bool HtmlElement:Previous()@</code>

Moves the current position to the previous element.
* Return : true if there is no more element. (same as @<code:lua>IsEmpty()@</code>)
```lua
if e:Tail() == false then
	repeat
		print(e:Name())
	until e:Previous()
end
```

 
## HtmlElement:Attribute
Function : @<code:lua>string HtmlElement:Attribute(sName)@</code>

Returns the value of the attribute '@<b>sName@</b>' of the current element. (empty string if not existed)
```lua
local img = html:GetElementByTagName("img")
print(img:Attribute("src"))
```

 
## HtmlElement:Name
Function : @<code:lua>string HtmlElement:Name()@</code>

Returns the tag name of the current element. (ex. "div", "p")

 
## HtmlElement:Value
Function : @<code:lua>string HtmlElement:Value()@</code>

Returns the value of the current element. \
If the element has only one plain text child, the text is returned.

 
## HtmlElement:Current
Function : @<code:lua>HtmlElement HtmlElement:Current()@</code>

Returns a new HtmlElement object which contains only the current element.

 
## HtmlElement:GetElementByClassName
Function : @<code:lua>HtmlElement HtmlElement:GetElementByClassName(sClassName)@</code>

Searches all descendant elements of the current element whose 'class' attribute includes '@<b>sClassName@</b>'.
* Return : HtmlElement object with the found elements. (nil if the current position is empty)

 
## HtmlElement:GetElementById
Function : @<code:lua>HtmlElement HtmlElement:GetElementById(sID)@</code>

Searches the descendant element of the current element whose 'id' attribute is '@<b>sID@</b>'.
* Return : HtmlElement object with the found element. (nil if the current position is empty)

 
## HtmlElement:GetElementByTagName
Function : @<code:lua>HtmlElement HtmlElement:GetElementByTagName(sTagName)@</code>

Searches all descendant elements of the current element with the tag name '@<b>sTagName@</b>'.
* Return : HtmlElement object with the found elements. (nil if the current position is empty)
```lua
local tables = html:GetElementByTagName("table")
local rows   = tables:GetElementByTagName("tr")	-- rows of the first table
```

 
## HtmlElement:html
Function : @<code:lua>string HtmlElement:html()@</code>

Returns the current element (including its children) as a HTML string. (empty string if the current position is empty)

 
## HtmlElement:text
Function : @<code:lua>string HtmlElement:text()@</code>

Returns the plain text of the current element and its children. (empty string if the current position is empty)
* The contents of 'head', 'meta', 'style', 'script' and 'link' elements are ignored.
* A tab character is inserted before 'td' elements, and a new-line character is inserted before 'tr', 'br', 'div', 'p', 'hr' and 'h1'~'h6' elements.
* HTML entities 'lt', 'gt', 'nbsp', 'amp' and 'quot' are decoded to their characters.
