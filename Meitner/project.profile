ProjectID = "Meitner"
-- Processing Unit TestDrive default verification environment
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\initialize.sp")					-- common initialization


-- Meitner processor environment
System.SetTitle("Meitner Processor Verification System")
System.ShowSplash("Profiles\\media\\splash.png")

-- Create memory
if System.CreateMemory((1024*1024) * 128,	ProjectID) == false then		-- main system memory : 128MB
	error("Memory is not ready.")
end
if System.CreateMemory((1024*1024) * 16,	ProjectID .. "_Display") == false then	-- Display configuration memory & etc..(register map) : 16MB
	error("Memory is not ready.")
end

-- Common Profiles
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SystemManager\\initialize.sp")		-- System management
--[[
--Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SystemRemote\\initialize.sp")		-- system remote
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\CodeAnalysis\\initialize.sp")		-- code analysis
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\XilinxSynthesis\\initialize.sp")	-- xilinx synthesis
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SystemMap\\initialize.sp")			-- system map
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SystemChart\\initialize.sp")		-- system chart
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\ScenarioTest\\initialize.sp")		-- scenario test
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\VirtualDisplay\\initialize.sp")		-- virtual display
--Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SerialConsole\\initialize.sp")	-- serial console
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\DesignMap\\initialize.sp")			-- design map
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\SerialConsole\\initialize.sp")		-- serial console

-- Project Profiles
Profile.Run("Profiles\\ALUTest\\initialize.sp")								-- ALU test
Profile.Run("Profiles\\RegisterMap\\initialize.sp")							-- register map
Profile.Run("Profiles\\FPGA_StarterKit\\initialize.sp")						-- FPGA Starter kit
Profile.Run("Application\\Example\\initialize.sp")							-- Examples
Profile.Run("Documents\\initialize.sp")										-- documents
Profile.Run("Driver\\initialize.sp")											-- driver
--]]