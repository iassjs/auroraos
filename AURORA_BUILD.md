# Aurora OS — Build & Flash (N0120, base Epsilon)

## Base

- **Base** : dernier firmware **NumWorks Epsilon** (clone `numworks/epsilon`, profondeur 1).
- **Cible** : **NumWorks N0120** (`PLATFORM=n0120`).
- **Customisations Aurora** :
  - App **LED Studio** (`epsilon/apps/led_studio/`) : contrôle LED RGB (R/G/B, luminosité, OFF/SOLID) via `Ion::LED`.
  - Ajout dans `EPSILON_APPS`, `apps_layout.csv`, icônes light/dark, i18n.
  - Workflow CI N0120 : `.github/workflows/aurora-n0120.yml`.

## Obtenir le `.dfu` / `.bin` (pas compilé ici)

Cet environnement n'a pas `arm-none-eabi-gcc`/`make`, donc aucun binaire n'a été généré localement. Utilise GitHub Actions :

1. Pousse ce dossier `firmware/` sur GitHub.
2. Ouvre **Actions** > **Aurora OS N0120 Build**.
3. Télécharge l'artifact **`aurora-n0120`** (contient les `.dfu`/`.bin` + `SHA256SUMS.txt`).

Le workflow exécute :

```bash
make PLATFORM=n0120 epsilon_userland.A.onboarding.dfu epsilon_userland.A.onboarding.allow3rdparty.dfu
make PLATFORM=n0120 epsilon_userland.A.onboarding.bin epsilon_userland.A.onboarding.allow3rdparty.bin
```

## Build local

Prérequis : toolchain ARM GNU, make, Python 3, dépendances Epsilon (voir doc Epsilon).

```bash
# Depuis la racine du repo firmware
make PLATFORM=n0120 epsilon_userland.A.onboarding.dfu
# ou .bin
make PLATFORM=n0120 epsilon_userland.A.onboarding.bin
```

## Flash DFU (N0120 jailbreak)

1. Éteindre la calculatrice.
2. Maintenir `6` + `Reset`, brancher USB.
3. Flasher le DFU :

```bash
dfu-util -a 0 -D epsilon_userland.A.onboarding.dfu
```

> Vérifie le slot/adresse attendu par ton bootloader/jailbreak N0120. Garde une voie de récupération DFU.

## LED Studio

- `Haut/Bas` : sélectionner R/G/B/Luminosité/Mode
- `Gauche/Droite` ou `+/-` : modifier
- `OK/EXE` : appliquer
- Modes : `0=OFF`, `1=SOLID`