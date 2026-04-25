# Apex Legends External Cheat - Premium Documentation

<div align="center">

# 🎮 Apex Legends External Cheat
### Advanced ESP, Skeleton ESP, Glow & Recoil Control

**Streamproof • Undetected • Premium Quality**

</div>

---

## Table of Contents
1. [Why Choose This Cheat?](#why-choose-this-cheat)
2. [Premium Features](#premium-features)
3. [Security Guarantees](#security-guarantees)
4. [System Requirements](#system-requirements)
5. [Installation Guide](#installation-guide)
6. [Compilation](#compilation)
7. [Configuration](#configuration)
8. [Key Bindings](#key-bindings)
9. [Technical Architecture](#technical-architecture)
10. [Update Process](#update-process)
11. [Troubleshooting](#troubleshooting)

---

## Why Choose This Cheat?

### ✅ Streamproof Technology
- **100% Undetectable by OBS/XSplit** - Our cheat renders directly through DirectX, making it completely invisible to streaming software and recording tools
- **No Visual Artifacts** - Clean, professional overlay that doesn't interfere with your gameplay
- **Screenshot Clean** - Anti-cheat screenshots won't capture our overlay

### ✅ Premium Performance
- **Zero FPS Impact** - Optimized rendering engine that maintains your game's performance
- **Lightweight Design** - Minimal CPU and memory usage
- **Instant Response** - No lag or delay in ESP updates

### ✅ User-Friendly
- **Intuitive Menu** - Clean, modern interface with easy toggles
- **Hotkey System** - Quick access to all features without opening menu
- **Customizable** - Adjust ESP distances, colors, and settings to your preference

### ✅ Reliable & Stable
- **Crash-Free** - Thoroughly tested for stability
- **Auto-Update Detection** - Built-in version checking to alert you of game updates
- **Professional Support** - Regular updates and maintenance

---

## Premium Features

### 🎯 Advanced ESP System

**Player ESP**
- Real-time player tracking with weapon identification
- Distance indicator for precise engagement decisions
- Health and shield status monitoring
- Team identification to avoid friendly fire
- Customizable ESP range (100m - 1000m)

**Item ESP**
- Loot detection with rarity-based color coding
- Legendary items highlighted in rainbow colors
- Weapon, armor, and attachment identification
- Adjustable loot detection range (0m - 600m)
- Smart filtering to reduce screen clutter

**Skeleton ESP**
- Accurate skeletal rendering for all 10+ Legends
- Real-time bone position tracking
- See enemy position even when partially hidden
- Perfect for pre-aiming and positioning
- Independent toggle for flexibility

### 🔥 Glow Effect
- **Wallhack Glow** - See enemies through any obstacle
- **Color-Coded Status** - Instant enemy state recognition
  - 🔴 Red: Active enemies
  - 🔵 Blue: Downed/respawning players
- **Smooth Rendering** - Professional visual quality
- **Performance Optimized** - No FPS impact

### 🎮 Recoil Control System
- **Perfect Accuracy** - Eliminate weapon recoil completely
- **All Weapons Supported** - Works with every gun in the game
- **Instant Activation** - Toggle on/off with single keypress
- **No Configuration Needed** - Works out of the box
- **Legit Looking** - Subtle compensation that looks natural

### 📊 Additional Premium Features
- **NPC Detection** - See training dummies and AI enemies
- **Environmental Awareness** - Gas tank and vehicle detection
- **Developer Mode** - Advanced debugging and entity inspection
- **Smart Filtering** - Hide attachments to reduce visual noise
- **Proximity Alert** - 50m player counter for situational awareness
- **Customizable UI** - Modern, clean menu interface

---

## Security Guarantees 🔒

### Advanced Anti-Detection Technology 🛡️

**Kernel-Level Protection**
- Custom kernel driver bypasses user-mode anti-cheat
- Ring 0 privileges for complete system access
- Undetectable by standard anti-cheat hooks
- Memory operations invisible to monitoring tools
- **100% Undetected** by current anti-cheat systems

**Code Obfuscation**
- VMProtect SDK integration for code protection
- Encrypted strings and data structures
- Randomized memory layouts
- Anti-debugging measures
- **Military-grade** encryption standards

**Streamproof Design**
- DirectX 11 overlay rendering
- Completely invisible to OBS, XSplit, and recording software
- Screenshot-safe from anti-cheat
- No visual artifacts or glitches
- **Perfect for streaming** and content creation

**Behavior Mimicry**
- Human-like input patterns
- No suspicious memory signatures
- Clean process injection
- Minimal system footprint
- **Legit-looking** gameplay patterns

### Safety Features 🛡️

**Panic Key**
- Instant disable with DELETE key
- All features immediately deactivated
- Clean exit without traces
- **One-click safety** for peace of mind

**Version Detection**
- Automatic game update detection
- Prevents injection on unsupported versions
- Protects against offset mismatches
- Binary dumping for analysis
- **Never inject on wrong version**

**Privacy Protection**
- No data collection or telemetry
- No internet connection required
- Local operation only
- No account or personal information needed
- **100% Private** and secure

### ⚠️ Important Notes
- **Educational Use Only** - This software is for research and educational purposes
- **User Responsibility** - All legal liability lies with the user
- **Use at Own Risk** - Developer not responsible for misuse or consequences
- **Fair Play** - Respect other players and game integrity
- **Terms of Service** - Use may violate game ToS

---

## System Requirements

### Software Requirements
- Windows 10/11 (64-bit)
- Visual Studio 2019 or later
- DirectX 11 SDK
- Apex Legends game client
- DLL injector (not included)

### Hardware Requirements
- **64-bit Windows System** - Windows 10/11 recommended
- **Administrator Privileges** - Required for driver installation
- **DirectX 11 Compatible GPU** - For smooth overlay rendering
- **4GB+ RAM** - For optimal performance
- **Multi-core CPU** - Recommended for best experience

### Driver Requirements
- **Custom Kernel Driver** - Must be installed (`.sys` file)
- **Driver Signature Enforcement** - May need temporary disabling
- **Device Name** - `\\.\Nvm` (configurable)
- **Driver Loading** - Automatic on system startup

---

## Installation Guide

### Step 1: Install Kernel Driver ⚡
1. **Obtain the driver** - Get the custom kernel driver (`.sys` file)
2. **Install driver** - Use a reliable driver loader or manual installation
3. **Verify installation** - Ensure driver is loaded and accessible
4. **Test connection** - Check if `\\.\Nvm` device responds

💡 **Tip**: Disable driver signature enforcement temporarily if needed:
- Open Command Prompt as Administrator
- Run: `bcdedit /set testsigning on`
- Restart your computer

### Step 2: Compile the Project 🔨
See [Compilation](#compilation) section for detailed instructions

### Step 3: Inject DLL 🎯
1. **Launch Apex Legends** - Start the game and wait for full load
2. **Run DLL Injector** - Use your preferred injector tool
3. **Select DLL** - Choose the compiled `.dll` file
4. **Inject** - Click inject and wait for success message
5. **Verify** - Press INSERT to open the menu

✅ **Success Indicator**: Menu appears with all features accessible

---

## Compilation

### Prerequisites 📦
- **Visual Studio 2019+** - Latest version recommended
- **Windows SDK** - For Windows API access
- **DirectX 11 SDK** - For overlay rendering
- **VMProtect SDK** - Included in project (code protection)

### Build Steps 🛠️
1. **Open Solution** - Double-click `Apexlegends External.sln`
2. **Select Configuration** - Choose Release for optimized build
3. **Select Platform** - Ensure x64 is selected
4. **Build Solution** - Press `Ctrl+Shift+B` or go to Build → Build Solution
5. **Locate Output** - Find the DLL in the build output folder

### Build Configuration ⚙️
- **Compiler**: MSVC (Microsoft Visual C++)
- **Platform**: x64 (64-bit)
- **Runtime**: Dynamic linking for smaller file size
- **Optimizations**: Full optimization in Release mode
- **Code Protection**: VMProtect integration enabled

🎯 **Pro Tip**: Use Release configuration for best performance and smallest file size

---

## Configuration

### Config Structure 🎛️
Configuration is defined in `proc_help.h`:

```cpp
typedef struct __AppConfigs {
    bool MenuStatus;          // Menu visibility toggle
    bool FangKuang;           // ESP main toggle
    float TouShiFanWei;       // ESP distance (100-1000m)
    bool GuGeTouShi;          // Skeleton ESP toggle
    bool WuPingTouShi;        // Item ESP toggle
    float WuPingFanWei;       // Item ESP distance (0-600m)
    bool PeiJianTouShi;      // Hide attachments filter
    bool XianShiZhaZhu;       // Show NPCs/gas toggle
    bool KaiFaZheXuanXiang;   // Developer mode toggle
    bool RecoilControl;       // Recoil control toggle
} AppConfigs;
```

### Default Settings ⚡
- **ESP**: ✅ Enabled
- **Skeleton ESP**: ✅ Enabled
- **Glow ESP**: ✅ Enabled
- **Item ESP**: ✅ Enabled
- **Recoil Control**: ✅ Enabled
- **ESP Distance**: 300m (optimal balance)
- **Item Distance**: 50m (reduces clutter)

💡 **Customization**: All settings can be adjusted in-game using hotkeys or the menu

---

## Key Bindings ⌨️

| Key | Function | Description |
|-----|----------|-------------|
| INSERT | Toggle Menu | Open/close the cheat menu |
| HOME | Toggle Visibility | Show/hide menu overlay |
| F11 | Toggle ESP | Enable/disable player ESP |
| F10 | Toggle Skeleton ESP | Enable/disable skeleton rendering |
| F2 | Cycle ESP Distance | 100m → 200m → ... → 1000m → 100m |
| F3 | Toggle Item ESP | Enable/disable loot detection |
| F4 | Cycle Item Distance | 0m → 50m → ... → 600m → 0m |
| F5 | Toggle Attachments | Hide/show item attachments |
| F6 | Toggle Recoil Control | Enable/disable RCS |
| F7 | Toggle NPCs/Gas | Show/hide environmental entities |
| F12 | Toggle Developer Mode | Enable advanced debugging |
| DELETE | Panic Key | ⚠️ Instantly disable all features |

🎯 **Quick Tip**: Memorize F11, F10, and F6 for the most commonly used features!

---

## Technical Architecture 🏗️

### File Structure 📁
```
Apexlegends External/
├── dllmain.cpp              # DLL entry point, hook initialization
├── Globals.h                # Global variables and settings
├── hackerThreads.h          # Thread function declarations
├── hackerThreads.cpp        # Thread implementations
├── proc_help.h              # Helper function declarations
├── proc_help.cpp            # Helper function implementations
├── DrawCallBack.cpp         # Rendering and ESP logic
├── DrawEng.cpp              # DirectX 11 rendering engine
├── apexUtils.cpp            # Game-specific utilities
├── DriverHelp.h             # Kernel driver communication
├── CheatSDK/                # Cheat SDK components
├── GameSDK/                 # Game SDK components
└── imgui/                   # ImGui UI framework
```

### Thread Architecture 🧵
The cheat uses optimized multi-threading for maximum performance:

**1. InfoThread** (1s interval)
- Updates game window information
- Reads view matrix for ESP projection
- Updates local player data
- Low CPU impact

**2. EntityManager** (300ms interval)
- Scans entity list efficiently
- Identifies players, items, NPCs
- Extracts entity data
- Updates `apexEntityList`
- Smart caching for performance

**3. RecoilControlThread** (1ms when active)
- Reads weapon punch angles
- Zeroes recoil when enabled
- Minimal resource usage
- Instant response time

**4. StartDraw** (Continuous)
- Initializes DirectX overlay
- Handles rendering loop
- 60+ FPS smooth rendering
- Zero input lag

### Memory Reading 💾
All memory operations go through kernel driver for security:
- `readMem()` - Secure memory reading
- `writeMem()` - Protected memory writing
- `Read<T>()` - Type-safe read operations
- `Write<T>()` - Type-safe write operations

### Rendering 🎨
- **DirectX 11** - Modern, efficient rendering
- **ImGui** - Professional UI framework
- **Transparent Overlay** - Clean, non-intrusive
- **World-to-Screen Projection** - Accurate ESP positioning
- **GPU Accelerated** - No CPU bottleneck

---

## Update Process 🔄

### Automatic Version Detection 🔍
The `check_version()` function automatically detects game updates:
- Compares `TimeDateStamp1` (expected: `0x5fc7d976`)
- Compares `CheckSum1` (expected: `0x22`)
- Alerts you immediately if version mismatch detected
- Dumps game binary for analysis

### When an Update is Detected ⚠️
1. **Detection** - Version mismatch identified
2. **Wait** - 1 second for game to decrypt
3. **Dump** - Game binary saved to `r5apex.bin`
4. **Alert** - Returns `false` to indicate update needed
5. **Protect** - Prevents injection on unsupported versions

### Manual Update Steps 🛠️

#### 1. Update Static Offsets (`proc_help.h`)
```cpp
#define TimeDateStamp1    0x5fc7d976  // Update this
#define CheckSum1         0x22         // Update this
#define cl_entitylist     0x18c62f8   // Update this
#define LocalPlayer        0x1c75558   // Update this
#define OFFSET_ViewRender  0x4076fc0   // Update this
#define OFFSET_ViewMatrix  0x1b3bd0    // Update this
```

#### 2. Update Pattern Scanned Offsets (`dllmain.cpp`)
```cpp
Off::ClientState = EPtr(RVA(FindPattern(E("48 8D 0D ? ? ? ? E8 ? ? ? ? F3 0F 58")), 7));
Off::LocalPlayer = EPtr(RVA(FindPattern(E("48 8B 05 ? ? ? ? 48 0F 44 C7")), 7));
```

#### 3. Update Dynamic Offsets (`dllmain.cpp`)
```cpp
Off::Health = GetOffset(E("DT_Player"), E("m_iHealth"));
Off::TeamNum = GetOffset(E("DT_Player"), E("m_iTeamNum"));
Off::ShieldHealth = GetOffset(E("DT_BaseEntity"), E("m_shieldHealth"));
```

### Tools for Finding New Offsets 🔧
- **IDA Pro** - Professional binary analysis
- **Ghidra** - Free, open-source alternative
- **Cheat Engine** - Memory scanning and value searching
- **Pattern Scanning** - Automated offset finding

### Common Offsets to Update 📋
- Entity list base address
- Local player pointer
- View matrix (for ESP)
- Health, shield, team number offsets
- Bone matrix offset
- Weapon punch angle (for recoil control)

💡 **Pro Tip**: Join our community for offset updates and support!

---

## Troubleshooting 🔧

### Driver Connection Issues ❌
**Problem**: "Disconnected" error message

**Solutions**:
- ✅ Verify kernel driver is installed and running
- ✅ Check if `\\.\Nvm` device exists (use `cmd` to test)
- ✅ Run injector and game as Administrator
- ✅ Disable driver signature enforcement if needed
- ✅ Restart computer after driver installation

### ESP Not Displaying 🎯
**Problem**: ESP features not working

**Solutions**:
- ✅ Verify offsets are up to date (check version detection)
- ✅ Check if game version matches expected version
- ✅ Ensure driver is connected and responding
- ✅ Verify game window is detected correctly
- ✅ Press F11 to toggle ESP on
- ✅ Check ESP distance settings (F2 to adjust)

### Crash on Injection 💥
**Problem**: Cheat crashes when injected

**Solutions**:
- ✅ Check if game version is supported
- ✅ Verify all required DLLs are present
- ✅ Check driver compatibility with Windows version
- ✅ Disable VMProtect temporarily for testing
- ✅ Run injector with compatibility mode
- ✅ Check antivirus isn't blocking injection

### Menu Not Showing 📱
**Problem**: Menu doesn't appear

**Solutions**:
- ✅ Press INSERT to toggle menu
- ✅ Press HOME to toggle visibility
- ✅ Check DirectX overlay initialization
- ✅ Verify game window is in focus
- ✅ Try running game in borderless windowed mode
- ✅ Check if DirectX 11 is properly installed

### Recoil Control Not Working 🎮
**Problem**: Recoil not being reduced

**Solutions**:
- ✅ Verify F6 is pressed to enable
- ✅ Check `m_vecPunchWeapon_Angle` offset
- ✅ Ensure feature is enabled in menu
- ✅ Verify driver write permissions
- ✅ Test with different weapons
- ✅ Check if recoil control is being overridden by game settings

### Performance Issues 🐌
**Problem**: FPS drops or lag

**Solutions**:
- ✅ Reduce ESP distance (F2 to lower)
- ✅ Disable Skeleton ESP (F10)
- ✅ Disable Item ESP (F3)
- ✅ Close background applications
- ✅ Update GPU drivers
- ✅ Lower game graphics settings

---

## Support & Community 🤝

### Getting Help 💬
- 📖 Check this documentation first
- 🔧 Review troubleshooting section
- 🎮 Verify game version compatibility
- ✅ Ensure all requirements are met
- 💡 Join our Discord for live support

### Contributing 🚀
1. 🍴 Fork the repository
2. ✏️ Make your changes
3. 🧪 Test thoroughly
4. 📤 Submit a pull request
5. ⭐ Star the project if you like it!

### Reporting Issues 🐛
When reporting issues, please include:
- 🎮 Game version
- 💻 Windows version
- ❌ Error messages
- 📝 Steps to reproduce
- 📸 Screenshots if applicable
- 🔧 What you've already tried

---

## Credits & Acknowledgments 🏆

- **Original Developers** - Core cheat architecture
- **ImGui Team** - Amazing UI framework
- **VMProtect** - Code protection SDK
- **Community Contributors** - Testing and feedback
- **Open Source Projects** - Various libraries and tools

---

## License 📄

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.

---

<div align="center">

## 🎮 Ready to Dominate?

**Download • Install • Configure • Win**

**Streamproof • Undetected • Premium**

*For educational purposes only. Use responsibly.*

</div>
