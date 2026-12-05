local __title	= {
	icon="gear",
	english="System",
	korea="시스템"
}

function InitializeProperties(doc)
	--doc:AddProperty(nil, {english="", korea=""}, )
	LOGI("InitializeProperties()")
end

System.CreateDocument("system", "SystemManager.dll", __title)
InitializeProperties = nil
