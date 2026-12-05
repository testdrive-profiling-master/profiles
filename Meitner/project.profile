-- Processing Unit TestDrive default verification environment
Profile.Run("$(TESTDRIVE_PROFILE)\\common\\initialize.sp")					-- common initialization


-- Meitner processor environment
System.SetTitle("Meitner Processor Verification System")
System.ShowSplash("Profiles\\media\\splash.png")

-- Create memory
if System.CreateMemory((1024*1024) * 128,	"Meitner") == false then		-- System memory : 128MB
	error("Memory is not ready.")
end
if System.CreateMemory((1024*1024) * 16,	"Meitner_Display") == false then	-- Display configuration memory & etc..(register map) : 16MB
	error("Memory is not ready.")
end

--[[
-- Common Profiles
RunProfile("$(TESTDRIVE_PROFILE)\\common\\SystemManager\\initialize.sp")		-- System management
--RunProfile("$(TESTDRIVE_PROFILE)\\common\\SystemRemote\\initialize.sp")		-- system remote
RunProfile("$(TESTDRIVE_PROFILE)\\common\\CodeAnalysis\\initialize.sp")		-- code analysis
RunProfile("$(TESTDRIVE_PROFILE)\\common\\XilinxSynthesis\\initialize.sp")	-- xilinx synthesis
RunProfile("$(TESTDRIVE_PROFILE)\\common\\SystemMap\\initialize.sp")			-- system map
RunProfile("$(TESTDRIVE_PROFILE)\\common\\SystemChart\\initialize.sp")		-- system chart
RunProfile("$(TESTDRIVE_PROFILE)\\common\\ScenarioTest\\initialize.sp")		-- scenario test
RunProfile("$(TESTDRIVE_PROFILE)\\common\\VirtualDisplay\\initialize.sp")		-- virtual display
--RunProfile("$(TESTDRIVE_PROFILE)\\common\\SerialConsole\\initialize.sp")	-- serial console
RunProfile("$(TESTDRIVE_PROFILE)\\common\\DesignMap\\initialize.sp")			-- design map
RunProfile("$(TESTDRIVE_PROFILE)\\common\\SerialConsole\\initialize.sp")		-- serial console

-- Project Profiles
RunProfile("Profiles\\ALUTest\\initialize.sp")								-- ALU test
RunProfile("Profiles\\RegisterMap\\initialize.sp")							-- register map
RunProfile("Profiles\\FPGA_StarterKit\\initialize.sp")						-- FPGA Starter kit
RunProfile("Application\\Example\\initialize.sp")							-- Examples
RunProfile("Documents\\initialize.sp")										-- documents
RunProfile("Driver\\initialize.sp")											-- driver
--]]