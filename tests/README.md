ECE 2230 MP2 test directory
Fall 2025

This folder contains most tests used for grading. Three scripts run the tests: run.sh, valrun.sh, check.pl.

To run all the test input files in the tests directory do:
    ./run.sh
    ./check.pl

To repeat the tests but with valgrind do:
    ./valrun.sh
    ./check.pl

To clean up between tests do:
   make clean
   make

Remember to also check for design requirements
   make design

This will safely delete the grading output files, object files, and executable
file

