# ForestShooter

Минимальный **first-person zombie shooter** на **Unreal Engine 5.6** (C++).

- Локация — лес с травой и тропинками, солнечный день.
- Персонаж от первого лица **без рук и ног** — видна только одна «рука», в которой пистолет.
- Стрельба пистолетом, **перезарядка на `R` без анимации**.
- Патроны **подбираются автоматически** при наступании на них (overlap).
- Противники-**зомби** ходят к игроку и бьют в ближнем бою.

Весь геймплей реализован на C++. Ассеты окружения (деревья, трава, зомби-модель, пистолет-модель) не коммитятся в репозиторий — их подгружают бесплатно из Fab / Megascans. Проект запускается «из коробки» с плейсхолдер-геометрией (куб вместо пистолета, капсула вместо зомби), дальше вы меняете меш в соответствующем Blueprint.

---

## 1. Требования

- **Unreal Engine 5.6.1** (Epic Games Launcher → Library → Install).
- **Visual Studio 2022** (Windows, компоненты «Game development with C++») или **Xcode 15+** (macOS), или **clang** (Linux).
- Git.

## 2. Первая сборка

```bash
git clone https://github.com/playnikita553-cpu/ForestShooter.git
cd ForestShooter
```

**Windows:**
1. Правый клик на `ForestShooter.uproject` → **Generate Visual Studio project files**.
2. Откройте `ForestShooter.sln`, конфигурация **Development Editor / Win64**, **Build** (F7).
3. Дабл-клик на `ForestShooter.uproject` — откроется редактор.

**macOS / Linux:**
```bash
"/Users/Shared/Epic Games/UE_5.6/Engine/Build/BatchFiles/Mac/GenerateProjectFiles.sh" ./ForestShooter.uproject
# Linux:
# "$UE_ROOT/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh" ./ForestShooter.uproject
```

В Content Browser → **C++ Classes → ForestShooter** должны появиться:
`FSCharacter`, `FSPistol`, `FSAmmoPickup`, `FSZombie`, `FSZombieAIController`, `FSGameMode`,
`FSPlayerController`, `FSHUD`, `FSHealthComponent`.

## 3. Настройка в редакторе (10–15 минут)

Код ожидает, чтобы вы один раз собрали Blueprint-ы и уровень.

### 3.1 Enhanced Input (`Content/Input/`)
- `IMC_Default` (Input Mapping Context).
- `IA_Move`   — Axis2D, WASD (стандартный набор модификаторов: Swizzle/Negate на S/A).
- `IA_Look`   — Axis2D, Mouse XY 2D-Axis.
- `IA_Jump`   — Digital, `Space Bar`.
- `IA_Shoot`  — Digital, `Left Mouse Button`.
- `IA_Reload` — Digital, `R`.

### 3.2 `BP_Player` (parent: `FSCharacter`)
- `Default Mapping Context` = `IMC_Default`.
- Привяжите все `IA_*` к соответствующим полям класса.
- `Pistol Class` = `BP_Pistol` (или оставьте `AFSPistol`).
- Замените `RightHandMesh` (сфера-плейсхолдер) на меш руки (Fab / Sketchfab CC0).

### 3.3 `BP_Pistol` (parent: `FSPistol`)
- Замените `PistolMesh` на модель пистолета.
- Сдвиньте `Muzzle` в дульный срез.
- Опционально: `Fire Sound`, `Muzzle Flash`, `Impact Effect`.

### 3.4 `BP_Zombie` (parent: `FSZombie`)
- Установите Skeletal Mesh и Anim Blueprint (Mixamo Zombie + Walk/Attack/Idle).

### 3.5 `BP_AmmoPickup` (parent: `FSAmmoPickup`)
- Замените `VisualMesh` на коробку патронов.

### 3.6 `BP_GameMode` (parent: `FSGameMode`)
- World Settings на карте → Game Mode Override = `BP_GameMode`.

### 3.7 Уровень `L_Forest` (`Content/Maps/L_Forest`)
1. File → New Level → Basic.
2. **Landscape**: режим Landscape → Create new. Материал `M_Landscape_Grass` (Starter Content / Megascans).
3. **Освещение «день/солнечно»** (в любом пустом месте уровня):
   - `Directional Light` — Intensity ~10, Rotation Pitch −45°.
   - `Sky Atmosphere`.
   - `Exponential Height Fog` (чуть тумана над землёй).
   - `Volumetric Cloud`.
   - `Sky Light` (Real-Time Capture).
   - `Post Process Volume` (Unbound) с включённым Auto Exposure.
4. **Трава**: материал ландшафта → `Grass Output` → `Landscape Grass Type` с мешем травы (Megascans `SM_Field_Grass_C`).
5. **Деревья**: режим Foliage, меши деревьев (Megascans Scots Pine / European Hornbeam), Paint density ~30.
6. **Тропинки**: Landscape → слой `Path` с грунтовым материалом, Paint узкими линиями.
7. **NavMesh**: перетащите `Nav Mesh Bounds Volume`, закрыв ландшафт. Нажмите `P` — без зелёной сетки зомби не пойдут.
8. `Player Start` на тропинку, расставьте несколько `BP_Zombie` и `BP_AmmoPickup`.

Нажмите **Play**.

## 4. Где взять бесплатные ассеты

| Что | Где |
|---|---|
| Forest pack (деревья, трава, камни) | [Fab – Megascans Tropical/Temperate Forest Biome](https://www.fab.com) |
| Landscape surfaces (grass, dirt) | Megascans Surfaces → фильтр Grass/Dirt |
| Zombie mesh + animations | [Mixamo](https://www.mixamo.com): character Zombie + Walk/Attack/Idle → FBX → Import в UE |
| FPS Hands (одна рука) | Fab «Free FPS Arms» / Sketchfab CC0 |
| Pistol static mesh | Fab / Sketchfab CC0, фильтр Free |
| SFX (выстрел, подбор) | [freesound.org](https://freesound.org) CC0 |

## 5. Архитектура кода

```
Source/ForestShooter/
├── ForestShooter.Build.cs
├── ForestShooter.h/.cpp           — module boilerplate
├── FSCharacter.h/.cpp             — FPS pawn, Enhanced Input, спавн пистолета
├── FSPistol.h/.cpp                — line-trace стрельба, instant reload
├── FSAmmoPickup.h/.cpp            — авто-подбор через overlap
├── FSZombie.h/.cpp                — ACharacter + melee overlap
├── FSZombieAIController.h/.cpp    — MoveToActor раз в 0.5 с
├── FSHealthComponent.h/.cpp       — HP + OnDied
├── FSGameMode.h/.cpp
├── FSPlayerController.h/.cpp
└── FSHUD.h/.cpp                   — Canvas: прицел + ammo + HP
```

### Ключевые решения
- **Без анимации перезарядки**: `AFSPistol::Reload()` сразу перекладывает патроны из резерва в магазин.
- **Авто-подбор**: `USphereComponent` профиль `OverlapAllDynamic`. При касании игроком — `AddReserveAmmo` у `EquippedPistol`, актор уничтожается.
- **Стрельба**: `LineTraceSingleByChannel` от камеры (а не от дула) — пуля всегда идёт в прицел. Урон `FPointDamageEvent` через `TakeDamage`.
- **Zombie AI**: минимальный `AAIController` без BehaviorTree. `MoveToActor(Player)` каждые `RepathInterval` секунд.
- **HP**: `UFSHealthComponent` на игроке и зомби, события `OnHealthChanged` / `OnDied`.

## 6. Smoke-test после запуска

1. Play → видно прицел, HP 100/100, ammo 12/24.
2. WASD / мышь / Space — движение, осмотр, прыжок.
3. LMB — жёлтая дебаг-линия трассы, `AmmoInMag` убывает.
4. Наступите на `BP_AmmoPickup` → актор исчезает, резерв растёт.
5. `R` — мгновенная перезарядка (без анимации, строго по ТЗ).
6. Зомби идут к игроку, при контакте бьют (HP убывает).
7. 3 попадания убивают зомби (60 HP / 25 урон).

## 7. Лицензия

MIT — см. `LICENSE`. Ассеты из Fab/Mixamo/Sketchfab имеют собственные лицензии.
