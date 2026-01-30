1. Introduction
---------------

This folder contains C++ source code for the task assignment defined in the pdf file the same folder:

ICEYE-Task-Assignment-Senior-Flight-Software-Engineer.pdf

It is a task to do simple satellite software simulation.
The task assignment explains how the system should work.
The source code contains explanations how the code works.


2. Platform
------------

The C++ source code has been succesfully built and executed in Linux Ubuntu 24.04.
In case one does not have this installed in the computer,
easiest way is to create VirtualBox virtual Ubuntu 24.04 machine.

Virtualbox download: https://www.virtualbox.org/wiki/Downloads
Ubuntu 24.04 virtualbox virtual machine download: https://www.osboxes.org/ubuntu/


3. Environment
---------------

In Ubuntu 24.04, install the needed C++ development tools. Give commands in the Ubuntu shell:

>sudo apt update && sudo apt upgrade
>sudo apt install build-essential
>sudo apt install cmake


4. Building the executable
--------------------------

give commands in shell in the directory where this README file is (Satellite-Software-Simulation directory):

>cmake -S. -Bbuild
>cmake --build build

The executable can be found in 
build/satellite-sw-simulation


5. Starting the simulation
--------------------------

Just run the executable build/satellite-sw-simulation in the Ubuntu shell.
The executable will execute different simulation use cases and print the progress to the shell.

>cd build
>./satellite-sw-simulation





