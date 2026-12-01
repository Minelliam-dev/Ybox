# Ybox

This project is aimed at recreating the missing dlls that an xbox game executable tries to load when running games,
it does NOT include any game files or assets, it is just a collection of dlls that you can then use to get xbox games 
starting on pc.

State: Initialization crash (4)

Currently requires the official xgameruntime.dll from Microsoft 
but working on making a replacement!


Currently working on:
- xmem.dll
- d3d12_xs.dll
- chad.dll (lol)
- xapu.dll
- XCRDAPI.dll
- GameInput.dll
- AcpHal.dll
- xg_xs.dll
- xgameruntime.dll

Planned:
- A dynamic shader Re-compiler (check shader info)


maybe some more coming soon.



Shader info:

the plan to go about shader compilation is to try and make a program that 
takes the shaders and translates and compiles them for your machine, 
if this will actually happen i don’t know, thats just the plan for now.

this is primarily to make the runtime execution speed faster because an interpreter 
would cause a lot of overhead when actually playing any games.


Setup:

this project was aimed to be as plug and play as possible,
the general setup will be:

- get you game files and executable                //NOT INCLUDED!!
- put the executable into the game files folder    //NOT INCLUDED!!
- put the dlls from this repo next to the executable
- run the exe (on linux using wine


This project is being tested on the GTA 6 game files and executable,
other games may be implemented in the future but this is the main goal for now.

(Also this project was made without the use of generative AI)
