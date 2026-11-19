# Clipper class

'@<b>Clipper@</b>' builds a polygon area by merging(union) rectangles, polygons and QR codes on an integer coordinate system, \
and compares two areas. (based on Clipper library) \
'@<b>SVGBuilder@</b>' exports Clipper areas to a SVG image file.

```lua
local area = Clipper()
area:AddRect(0, 0, 100, 50)
area:AddPolygon({{100, 0}, {150, 25}, {100, 50}})

local svg = SVGBuilder()
svg:AppPaths(area, {fill = 0xFF80C0FF, stroke = 0xFF000000, stroke_width = 1})
svg:ExportToFile("area.svg", {scale = 2, margin = 10})
```

 
## Clipper:AddRect
Function : @<code:lua>Clipper:AddRect(x, y, width, height)@</code>

Adds(union) a rectangle to the area.
* x, y : left-top position of the rectangle.
* width, height : size of the rectangle.

 
## Clipper:AddPolygon
Function : @<code:lua>Clipper:AddPolygon(tPoints, offset_x, offset_y)@</code>

Adds(union) a closed polygon to the area.
* tPoints : Lua array table of points. Each point is a table of @<code:lua>{x, y}@</code>.
* offset_x, offset_y : (optional) offset added to all points. (default : 0)
```lua
area:AddPolygon({{0, 0}, {10, 0}, {5, 10}}, 100, 100)	-- triangle at (100,100)
```

 
## Clipper:AddQRCode
Function : @<code:lua>Clipper:AddQRCode(sText, scale, offset_x, offset_y)@</code>

Encodes '@<b>sText@</b>' to a QR code (error correction level Q, 8-bit mode), and adds(union) each dark module of the QR code as a square to the area.
* sText : text string to encode.
* scale : (optional) size of one QR code module. (default : 1)
* offset_x, offset_y : (optional) offset in QR code module unit. (default : 0) The real position is (module position + offset) * scale.
```lua
local qr = Clipper()
qr:AddQRCode("https://testdrive-profiling-master.github.io/", 4)
```

 
## Clipper:Compare
Function : @<code:lua>bool Clipper:Compare(clipper)@</code>

Compares the area with another Clipper object '@<b>clipper@</b>'.
* Return : true if both areas are exactly the same. (XOR of both areas is empty)

 
## Clipper:CompareInclusive
Function : @<code:lua>bool Clipper:CompareInclusive(clipper)@</code>

Checks whether the area is fully included in another Clipper object '@<b>clipper@</b>'.
* Return : true if this area is a subset of '@<b>clipper@</b>' area. (this area - '@<b>clipper@</b>' area is empty)
```lua
local a, b = Clipper(), Clipper()
a:AddRect(10, 10, 10, 10)
b:AddRect(0, 0, 100, 100)
print(a:CompareInclusive(b))	-- true
print(b:CompareInclusive(a))	-- false
```

 
## SVGBuilder:AppPaths
Function : @<code:lua>SVGBuilder:AppPaths(clipper, tStyle)@</code>

Adds the area of the Clipper object '@<b>clipper@</b>' to the SVG image with the drawing style.
* clipper : Clipper object to draw.
* tStyle : (optional) style table. Colors are 32-bit 0xAARRGGBB format numbers, and alpha is used as opacity.
** fill : fill color. (default : 0xFFFFFFCC)
** stroke : outline color. (default : 0xFF000000)
** stroke_width : outline width. (default : 0.8)
** shadow : true to display the coordinates of each vertex. (default : false)

 
## SVGBuilder:ExportToFile
Function : @<code:lua>bool SVGBuilder:ExportToFile(sFileName, tStyle)@</code>

Saves all added areas to the SVG file '@<b>sFileName@</b>'.
* tStyle : (optional) export option table.
** scale : drawing scale. (default : 10)
** margin : margin around the image. (default : 0)
* Return : true if the file is saved.
