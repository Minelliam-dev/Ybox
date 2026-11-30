# Ybox

This project is aimed at recreating the missing dlls that an xbox game executable tries to load when running games,
it does NOT include any game files or assets, it is just a collection of dlls that you can then use to get xbox games 
starting on pc.

State: Missing DLL crash


Currently working:
- xmem.dll
- d3d12_xs.dll
- chad.dll (lol)

Planned:
- GameInput.dll
- AcpHal.dll

maybe some more coming soon.

Setup:

this project was aimed to be as plug and play as possible,
the general setup will be:

- get you game files and executable                //NOT INCLUDED!!
- put the executable into the game files folder    //NOT INCLUDED!!
- put the dlls from this repo next to the executable
- run the exe (on linux using wine)


This project is being tested on the GTA 6 game files and executable,
other games may be implemented in the future but this is the main goal for now.

(Also this project was made without the use of generative AI)
