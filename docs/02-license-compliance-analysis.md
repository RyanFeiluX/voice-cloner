# Qt License Compliance Risk Analysis & Mitigation Plan

## 1. Qt License Landscape Overview

Qt offers three licensing tiers:

| License | Cost | Source Code | Linking | Distribution |
|---------|------|-------------|---------|--------------|
| **GPLv3** | Free | Must be fully open-sourced | Static OK | Unrestricted |
| **LGPLv3** | Free | App code can stay closed | **Dynamic only** | Must meet LGPL conditions |
| **Commercial** | Paid (see §6) | Fully proprietary | Static OK | Unrestricted |

## 2. LGPLv3 Compliance Requirements (Detailed)

If using LGPLv3, you **must** satisfy **all** of the following obligations:

### 2.1 Dynamic Linking (Critical)

- **Static linking** of Qt into your application makes the entire binary a "Combined Work" — your app code would then fall under LGPL, requiring you to open-source it.
- You **must** dynamically link Qt (`.dll` / `.so` / `.dylib`).
- Users must be able to **replace** the Qt shared libraries at runtime.

### 2.2 Source Code Delivery

- You must deliver the **complete source code** of all Qt libraries you used (including unmodified versions), or provide a **written offer** with instructions on how to obtain it.
- A link to `qt.io` is **not sufficient** — the source must be under your control.
- Your application's own source code can remain proprietary.

### 2.3 Re-linking & Modification

- Users must be able to **re-link** your application against a modified Qt library.
- LGPLv3 explicitly requires that the user can **run the re-linked binary** on the target device.
- You must provide all necessary tools/information to enable this.

### 2.4 Attribution & Notices

- Include the **Qt copyright notice** and LGPL license text in your application.
- Display a prominent notice that Qt is used (e.g., an "About" dialog with "About Qt").
- This must be visible during normal application use.

### 2.5 No Additional Restrictions

- You **cannot** impose terms that restrict LGPL freedoms (e.g., no "app store restrictions that prevent re-linking").
- App stores with policies conflicting with LGPL may be problematic.

### 2.6 GPL-Only Modules (Trap Risk)

Some Qt modules are **GPL-only** (no LGPL option):

| Module | License | Risk |
|--------|---------|------|
| Qt Graphs | GPLv3 | **High** — would force your app to be GPLv3 |
| Qt GRPC | GPLv3 | **High** — same as above |
| Qt WebEngine | LGPLv2.1 | Medium — different LGPL version |
| Qt Multimedia | LGPLv3 OR GPLv3 | Low — can choose LGPL |

**If any GPL-only module is used, your entire application must be GPL.** This is a critical trap.

## 3. Risk Assessment Matrix

| Risk | Likelihood | Impact | Severity | Description |
|------|-----------|--------|----------|-------------|
| Static linking accidentally used | High | Critical | **HIGH** | Using CMake `QT_STATIC` or bundled static Qt in installer — forces open-sourcing entire app |
| GPL-only module pulled in | Medium | Critical | **HIGH** | QtGraphs, QtGRPC, or other GPL modules inadvertently included |
| Missing LGPL license text | Medium | High | **HIGH** | Failing to ship LGPL files with distribution |
| Missing copyright notice | Medium | High | **MEDIUM** | No "About Qt" dialog or license page |
| Incomplete source offer | Medium | High | **MEDIUM** | No written offer or web page with Qt source |
| User re-linking blocked | Low | Medium | **LOW** | App store restrictions or DRM preventing library swap |
| OpenSSL deployment | Low | Medium | **LOW** | Qt Network may need OpenSSL — separate license obligations |
| Revenue/license violation | Low | Critical | **MEDIUM** | Using LGPL commercially without meeting all terms → loss of license rights |

## 4. Mitigation Plan

### 4.1 Primary Mitigation: Dynamic Linking + LGPL Compliance

| Action | Implementation |
|--------|----------------|
| **Use dynamic linking** | CMake: set `BUILD_SHARED_LIBS=ON`; use `windeployqt` to ship `.dll` files alongside app |
| **Never use static Qt** | Prohibit `QT_STATIC` macro; no static Qt builds in CMake presets |
| **Ship Qt DLLs separately** | Ensure Qt `.dll` files are in the install directory but replaceable by the user |
| **Include LGPL text** | Bundle `LICENSE.LGPLv3` and `LICENSE.GPL3` in the installer |
| **Add "About Qt" dialog** | Call `QDesktopServices::openUrl("https://qt.io")` or use `QApplication::aboutQt()` |
| **Create source offer page** | Host Qt source code download links on a project webpage or include a `COPYING` directory |
| **Avoid GPL-only modules** | Audit dependencies: never use QtGraphs, QtGRPC, or other GPL-only add-ons |

### 4.2 Module Audit Checklist

Before building, verify no GPL-only modules are included:

```
# Required modules (all LGPL-compatible):
Qt::Core        ✅ LGPLv3
Qt::Quick       ✅ LGPLv3
Qt::Qml         ✅ LGPLv3
Qt::Network     ✅ LGPLv3
Qt::Gui         ✅ LGPLv3

# FORBIDDEN modules (GPL-only):
Qt::Graphs      ❌ GPLv3 — DO NOT USE
Qt::GRPC        ❌ GPLv3 — DO NOT USE
```

### 4.3 Distribution Packaging Compliance

For a Windows standalone app:

```
voice-cloner/
├── VoiceCloner.exe           # Your application
├── Qt6Core.dll               # Dynamic Qt libraries
├── Qt6Quick.dll
├── Qt6Qml.dll
├── Qt6Network.dll
├── Qt6Gui.dll
├── platforms/
│   └── qwindows.dll          # Qt platform plugin
├── LICENSE                   # Your application license
├── LGPLv3.txt                # LGPL license text (required)
├── GPLv3.txt                 # GPL license text (required)
└── QtSourceOffer.txt         # Written offer for Qt source code
```

The `QtSourceOffer.txt` should contain:
> "This application uses Qt libraries licensed under LGPLv3. The complete source code of the Qt libraries as used in this distribution is available at [URL] or by written request to [email]."

### 4.4 Alternative Mitigation: Commercial License

If LGPL compliance is too burdensome or the risk is unacceptable:

| Factor | LGPL Approach | Commercial Approach |
|--------|--------------|---------------------|
| **Cost** | Free | ~$546/yr (Small Business) or ~$2,170/yr (Professional) per developer |
| **Source code** | Must ship Qt source + written offer | Fully proprietary, no disclosure |
| **Static linking** | Prohibited | Allowed |
| **App store** | Must meet re-linking requirements | Fully compatible |
| **Legal risk** | Medium — compliance errors → license loss | Low — contract-based |
| **Support** | Community only | Priority technical support |

### 4.5 Recommended Decision Path

```
                    ┌─────────────────────────┐
                    │ Is this a commercial     │
                    │ product for sale?        │
                    └──────────┬──────────────┘
                               │
                    ┌──────────▼──────────────┐
                    │ YES: Can you budget      │
                    │ $546-$2,170/yr per dev?  │
                    └──────┬──────────┬───────┘
                           │          │
                    YES    │          │   NO
                           │          │
                    ┌──────▼───────┐  ┌▼──────────────────┐
                    │ COMMERCIAL   │  │ LGPL: Full dynamic │
                    │ LICENSE      │  │ linking + all      │
                    │ (safest)     │  │ obligations met?   │
                    └──────────────┘  └───┬──────────┬────┘
                                          │          │
                                   YES    │          │   NO
                                          │          │
                               ┌──────────▼───────┐ ┌▼──────────────┐
                               │ LGPL compliant   │ │ GPL: Open-    │
                               │ distribution     │ │ source entire │
                               └──────────────────┘ │ application   │
                                                    └───────────────┘
```

## 5. Specific Risks for This Project

| Item | Risk Level | Notes |
|------|-----------|-------|
| `QtQuick` (QML) | ✅ Low | LGPLv3 — fully compatible |
| `QtNetwork` (HTTP calls) | ⚠️ Medium | May need OpenSSL at runtime — deploy OpenSSL DLLs and note their licenses |
| `QtQml` (QML engine) | ✅ Low | LGPLv3 — fully compatible |
| Standalone packaging | ⚠️ Medium | Must use `windeployqt` with shared libs; never bundle static Qt |
| Compact distribution | ⚠️ Medium | LGPL requires shipping Qt DLLs (~30-50MB) — unavoidable if using LGPL |

## 6. Qt Commercial Pricing Reference

| Tier | Price | Revenue Limit | Notes |
|------|-------|--------------|-------|
| Small Business | €546/yr (~$618) | ≤ €1M annual revenue | Max 3 licenses per company |
| Professional | ~$2,170/yr (paid monthly) | No limit | Per-developer, desktop |
| Enterprise | Custom quote | No limit | Full modules + premium support |

**Note:** Pricing is per developer per year. A 1-developer team could use Small Business tier at ~$618/yr if eligible.

## 7. Final Recommendation

| Strategy | When to Use |
|----------|------------|
| **LGPLv3 + Dynamic Linking** | Internal tool, open-source project, or budget-constrained — can meet all LGPL obligations |
| **Qt Commercial (Small Business)** | Commercial product, need compact static distribution, or want to avoid LGPL compliance burden |
| **Avoid Qt entirely** | If LGPL compliance is too risky — consider alternatives like GTK4 (LGPL, simpler) or Flutter (BSD) |

**For this voice-cloner project**, if it is intended for **commercial distribution** and you want a **compact standalone package**, I recommend the **Qt Commercial Small Business license** (€546/yr) to eliminate LGPL compliance risk entirely. If budget is constrained, LGPLv3 with strict dynamic linking is viable but requires diligent compliance.

---

Shall I proceed to finalize the architecture based on your chosen licensing strategy (LGPL or Commercial)?
