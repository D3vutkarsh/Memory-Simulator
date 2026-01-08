@echo off
echo Running Memory Simulator Test...
..\memsim.exe < workload.txt > output_log.txt
echo Test Complete! 
echo Check tests/output_log.txt for results.
pause