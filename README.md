# SnowOut

**SnowOut** is a 2D survival platformer with an action-packed vehicle finale.

## Story & Setting

Set high in the mountains during a fierce night storm, the game follows a climber whose camp is buried by a sudden, massive avalanche. You survive at the bottom of a deep canyon, cut off from your team. With your radio broken, your GPS shattered, and temperatures dropping fast, you are in serious danger.
To stay warm and call for help, you must climb up to an old weather station on the mountain ridge. Making your way past rubble, deep ice cracks, and abandoned tunnels, you search old camps for gear that lets you reach higher paths. Near the top pass, you find a heavy snow vehicle with a giant ice plow. You refuel it, smash through the garage gates, and speed up the mountain road—crashing through walls of ice to reach the station.

## Key Features

* **Atmospheric High-Altitude Survival:** Traverse treacherous night-time mountain terrain amid a raging winter blizzard. 
* **Exploration & Progression:** Explore abandoned mining workings and forgotten camps to recover climbing gear that unlocks new vertical paths.
* **Action-Packed Finale:** Take control of a heavy-duty snowcat with an icebreaker blade to plow through frozen blockades in the final push to the summit.

## Tech Stack

* **Engine:** Cocos2d-x 3.17.2
* **Language:** C++
* **Platform:** Windows (PC)

### Prerequisites
* [Cocos2d-x 3.17.2](https://www.cocos.com/en/cocos2dx-download)
* Visual Studio 2026 with the **Desktop development with C++** workload (toolset `v145`)

## Setup

The engine is not stored in this repository (`cocos2d/` is listed in `.gitignore`), so everyone has to add it locally.

1. Clone the repository.
2. Copy Cocos2d-x 3.17.2 into the `cocos2d/` folder in the project root.
3. In each of these engine files, replace every `<PlatformToolset>v143</PlatformToolset>` with `<PlatformToolset>v145</PlatformToolset>` (if your copy has a different version there, set it to `v145` too):
   * `cocos2d/cocos/2d/libcocos2d.vcxproj`
   * `cocos2d/cocos/editor-support/spine/proj.win32/libSpine.vcxproj`
   * `cocos2d/external/recast/proj.win32/librecast.vcxproj`
4. Open `proj.win32/SnowOut.sln`, select **Debug** / **Win32** and press **F5**.

## Team Rules

* Everyone uses the same engine version (3.17.2) and toolset (`v145`). Do not change the toolset without agreeing on it first.
* Changes inside `cocos2d/` are not pushed to GitHub. Tell the team about them and document them here.
* When you add a `.cpp` or `.h` file, register it in `proj.win32/SnowOut.vcxproj` and `proj.win32/SnowOut.vcxproj.filters` (Visual Studio does this when you add the file through the project).
* Run `git pull` before you start working and before you push.
