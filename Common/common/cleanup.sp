System.Execute("cleanup_all.bat")
System.ConsoleClear()
System.Execute("HierarchicalMake", ". -arg \"clean\"", "$(TESTDRIVE_PROFILE)Common\\")
System.Execute("HierarchicalMake", ". -arg \"clean\"", "$(PROJECT)Application\\")
System.Execute("HierarchicalMake", ". -arg \"clean\"", "$(PROJECT)System\\SubSystems\\")

print("\27[34m◈ System clean-up is done!\27[0m\n")
