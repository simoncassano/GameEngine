# Projektöversikt – GameEngine

Detta dokument ger en översikt över hur programmet fungerar, vad varje fil ansvarar för, hur projektet byggs och körs samt var vi befinner oss just nu.

---

## 1. Övergripande idé & arkitektur

Projektet (CPROG-kursprojektet i C++23 + SDL3) är uppdelat i två tydligt separerade delar:

1. **Spelmotorn (`include/Engine/` & `src/Engine/`, `namespace GameEngine`)**
   Kapslar in all SDL3-kod (fönster, rendering, texturer, input, kamera, spelloop, kollisioner och text). Spelprogrammeraren ska inte behöva inkludera SDL-headers direkt.
2. **Spelet (`include/Game/`, `src/Game/` & `src/Main.cpp`)**
   Ett 2D-top-down arkadspel byggt ovanpå spelmotorn. Spelobjekt ärver från `GameEngine::Sprite` och implementerar sitt eget beteende.

### Hur spelloopen fungerar (varje frame i `Engine::run()`)

Programmet startar i [src/Main.cpp](../src/Main.cpp), som konfigurerar motorn, lägger till `Player` och 6 `Enemy`, kopplar kameran till spelaren och anropar `engine.run()`. Varje varv i loopen (60 FPS) gör:

1. **Events (`SDL_PollEvent`)** – Fönsterstängning avslutar loopen. Tangenttryck (utan key-repeat) och musklick skickas till alla aktiva sprites via `onKeyDown` / `onMouseDown`.
2. **Update (`tick`)** – Alla sprites uppdaterar sin logik (t.ex. rörelse via `isKeyDown`).
3. **Collisions** – Alla par av sprites kontrolleras för rektangelöverlappning (`collidedWith`). Vid träff anropas `onCollisionWith` på båda objekten.
4. **Add / Remove** – Nya eller borttagna sprites (`spritesToAdd` / `spritesToRemove`) appliceras först efter iterationen så att listan inte ändras mitt i en loop.
5. **Draw** – Kameran uppdateras (`camera.update()`), skärmen rensas, bakgrunden ritas kaklad över hela kartan, och alla sprites ritas med kamera-offset.
6. **FPS-begränsning** – Väntar (`SDL_Delay`) resten av framens tid.

---

## 2. Fil-för-fil: Ansvar och innehåll

### Spelmotorn (`Engine`)

- **[include/Engine/Constants.h](../include/Engine/Constants.h)**
  Håller globala konstanter i `namespace constants`: fönsterstorlek (`640×480`), kartstorlek (`1280×960`), basvägen `gResPath` (`"./resources/"`) samt sökvägar till alla bilder och ljudfiler (`player_str`, `enemy_str`, `bullet_str`, `background_str`, `sample_str`).
- **[include/Engine/Engine.h](../include/Engine/Engine.h)** & **[src/Engine/Engine.cpp](../src/Engine/Engine.cpp)**
  Kärnan i spelmotorn:
  - `EngineConfig`: konfigurationsstruct för FPS, fönstertitel samt skärm-/kartstorlek.
  - `Key`: motorns egen enum (`Left`, `Right`, `Up`, `Down`, `Space`, `Escape`, `W`, `Other`) som översätts från SDL-tangenter internt i `Engine.cpp`.
  - `Engine::Camera`: inre klass som beräknar vilken del av kartan som syns i fönstret. Kan följa en sprite via `follow(SpritePtr)` (sparas som `std::weak_ptr` så den inte hindrar att spriten tas bort) eller centrera på kartan via `centerOnMap()`. Klämmer koordinaterna så kameran aldrig visar utanför kartans gränser.
  - `Engine`: initierar/stänger SDL3, äger `SDL_Window`, `SDL_Renderer`, bakgrundstextur och sprite-vektorerna (`sprites`, `spritesToAdd`, `spritesToRemove`). Exponerar `add()`, `remove()`, `setBackground()` (kaklas över kartan med `SDL_RenderTextureTiled`), `run()`, `quit()`, `isKeyDown()`, `getWidth()`/`getHeight()` (returnerar kartstorlek) och `getCamera()`.
- **[include/Engine/Sprite.h](../include/Engine/Sprite.h)** & **[src/Engine/Sprite.cpp](../src/Engine/Sprite.cpp)**
  Abstrakt basklass för alla grafiska spelobjekt (ärver från `std::enable_shared_from_this<Sprite>` och förbjuder kopiering för att förhindra värdesemantik/slicing):
  - Laddar bild till `SDL_Texture*` via `SDL3_image` med `SDL_SCALEMODE_NEAREST` (skarp pixelart) och skapar en `Hitbox` (`x, y, width, height`) utifrån bildstorlek × `scale`.
  - Ritar sig själv roterad efter `Direction` (`UP`, `RIGHT`, `DOWN`, `LEFT`) justerat med kamerans position.
  - Tillhandahåller `move()`, `setPosition()`, `setDirection()`/`getDirection()`, AABB-kollision (`collidedWith()`) och `isOffScreen()` (kontrollerar mot hela kartans gränser).
  - Virtuella metoder för subklasser: `tick(Engine&)` (måste implementeras), samt valfria `onKeyDown()`, `onMouseDown()` och `onCollisionWith()`.
- **[include/Engine/Label.h](../include/Engine/Label.h)** & **[src/Engine/Label.cpp](../src/Engine/Label.cpp)**
  Textkomponent byggd på `SDL3_ttf` (tänkt för t.ex. HP-bars och poängräknare):
  - Laddar en `.ttf`-font och renderar texten till en cachad `SDL_Texture*` (`rebuildTexture()`), som bara byggs om när text eller färg ändras (`setText()`, `setColor()`).
  - Stöder `setPosition()` och `worldSpace`: `false` ritar i skärmkoordinater (HUD), `true` ritar i världskoordinater (följer kameran, t.ex. text ovanför en fiende).
  - **OBS:** Klassen är färdigskriven men **ännu inte inkopplad i `Engine`** (se avsnitt 4 nedan).

### Spelet (`Game`)

- **[src/Main.cpp](../src/Main.cpp)**
  Startpunkten. Skapar `Engine` (60 FPS, titel `"Shooter"`), sätter bakgrundsbilden, skapar en `Player` längst ner i mitten av kartan, kopplar kameran till spelaren (`engine.getCamera().follow(player)`), spawnar 6 `Enemy` i övre delen av kartan och anropar `engine.run()`.
- **[include/Game/Player.h](../include/Game/Player.h)** & **[src/Game/Player.cpp](../src/Game/Player.cpp)**
  Spelarfiguren (`scale = 4.0`, `speed = 4.0`):
  - `tick()`: läser piltangenterna via `engine.isKeyDown(...)`, flyttar och roterar spelaren i rörelseriktningen samt håller den inom kartans gränser (`std::clamp`).
  - `onKeyDown()`: `Space` skjuter en `Bullet` från spelarens mitt i riktningen spelaren tittar; `Escape` anropar `engine.quit()`.
  - `onCollisionWith()`: om spelaren träffar en `Enemy` avslutas spelet direkt (`engine.quit()`).
- **[include/Game/Enemy.h](../include/Game/Enemy.h)** & **[src/Game/Enemy.cpp](../src/Game/Enemy.cpp)**
  Fiender (`scale = 4.0`):
  - Får en slumpmässig hastighet (`±1..3` i x och y) i konstruktorn.
  - `tick()`: flyttar fienden och studsar mot kartans sidor samt håller sig i övre halvan av kartan (`engine.getHeight() / 2`).
- **[include/Game/Bullet.h](../include/Game/Bullet.h)** & **[src/Game/Bullet.cpp](../src/Game/Bullet.cpp)**
  Projektiler (`scale = 2.0`, `speed = 8.0`):
  - Flyger rakt i den `Direction` som angavs när skottet skapades.
  - `tick()`: flyttar skottet och tar bort sig själv om `isOffScreen(engine)` är sant.
  - `onCollisionWith()`: vid träff på en `Enemy` tas både fienden och skottet bort direkt.

### Bygge, resurser och dokumentation

- **[Makefile](../Makefile)**
  Bygger alla `.cpp`-filer i `src/`, `src/Engine/` och `src/Game/` med `g++-16 -std=c++23 -Wall -O0 -g` (konfigurerad för Apple Silicon/Homebrew; Windows/Intel-rader finns utkommenterade) och länkar `-lSDL3 -lSDL3_image -lSDL3_ttf` till `build/debug/play`.
- **[.vscode/tasks.json](../.vscode/tasks.json)** & **[.vscode/launch.json](../.vscode/launch.json)**
  Bygg- och debugkonfiguration i VS Code (`make` → kör `build/debug/play` med `lldb`).
- **`resources/`**
  - `images/`: `tile_0006.png` (spelare), `tile_0057.png` (fiende), `bullet.png` (skott), `images.png` (bakgrund).
  - `sounds/`: `sample.wav` (används inte än).
  - `fonts/`: för närvarande tom (behöver en `.ttf`-fil innan `Label` kan användas).
- **[doc/Projektbeskrivning.md](Projektbeskrivning.md)**
  Kursens fullständiga kravspecifikation (BASNIVÅ, frivilliga tilläggsnivåer, filstruktur, krav på `ReadMe.txt` och rapport).
- **[doc/Tasks.md](Tasks.md)**
  Gruppens egen att-göra-lista.
- **`_exempelfiler/`**
  Kursens SDL2/SDL3-exempelkod (ingår inte i bygget, bara referens).

---

## 3. Så bygger och kör man lokalt

1. Öppna projektet i VS Code eller terminalen i projektets rotmapp.
2. Kontrollera att rätt kompilator och sökvägar är aktiva i [Makefile](../Makefile) (Mac ARM med Homebrew + `g++-16` är aktivt som standard; för Windows/Intel-Mac kommenteras motsvarande rader in).
3. Kör:
   ```bash
   make && ./build/debug/play
   ```
   *(Viktigt: kör från projektets rotmapp så att den relativa sökvägen `./resources/` fungerar.)*
4. **Kontroller i spelet:** Piltangenterna = flytta, `Space` = skjut, `Escape` = avsluta.

---

## 4. Var vi står nu & vad som är bra att ta tag i härnäst

### Kända luckor / halvfärdiga delar att känna till

- **`Label` är inte inkopplad i `Engine` ännu:**
  För att kunna använda `Label` behövs:
  1. `TTF_Init()` i `Engine`-konstruktorn och `TTF_Quit()` i `Engine::~Engine()` (samt `#include <SDL3_ttf/SDL_ttf.h>`).
  2. Hantering av labels i `Engine` (t.ex. `add(LabelPtr)`, `remove(LabelPtr)` och en loop som anropar `label->draw(*this)` i `Engine::run()` efter att sprites ritats).
  3. En `.ttf`-font i `resources/fonts/` och en sökvägskonstant i [include/Engine/Constants.h](../include/Engine/Constants.h).
- **`EngineConfig` vs `Constants.h`:**
  `EngineConfig` har fälten `screenWidth`, `screenHeight`, `mapWidth`, `mapHeight`, men [src/Engine/Engine.cpp](../src/Engine/Engine.cpp) använder fortfarande `constants::gScreenWidth`/`gMapWidth` direkt. Om motorn ska vara helt fristående från spelets konstanter bör `Engine` och `Camera` läsa dessa mått från `config` istället.
- **Liten avvikelse mot [doc/Tasks.md](Tasks.md):**
  - `"Koppla ihop kartans target till player"` står som kvar, men är redan gjort i [src/Main.cpp](../src/Main.cpp) (`engine.getCamera().follow(player)`).
  - `"Enemies ska genereras en bit utanför kameran"` står markerad som `FÄRDIGT`, men i nuvarande [src/Main.cpp](../src/Main.cpp) skapas fienderna fortfarande på fasta positioner längst upp på kartan.
- **Git-tips:** `build/debug/play` och `.dSYM`-filerna är incheckade i repot och ändras vid varje bygge, vilket lätt kan ge merge-konflikter vid `git pull`.

### Kvarvarande uppgifter (enligt [doc/Tasks.md](Tasks.md) och [doc/Projektbeskrivning.md](Projektbeskrivning.md))

1. **Engine:** Koppla in `Label` i `Engine` (TTF init/quit + lägga till/ta bort/rita labels).
2. **Spelet:**
   - HP och skada på `Enemy` och `Player` (istället för att fiender dör på ett skott / spelaren avslutar direkt), visat med `Label`.
   - Spawna nya fiender löpande (en bit utanför kamerans vy) och öka svårighetsgraden över tid.
   - Låt skott försvinna vid kamerans kant istället för kartans kant.
   - Byta till en snyggare bakgrundsbild.
3. **Inför inlämning:** Städa kod och kommentarer, kontrollera filstruktur/separation mot BASNIVÅ-kraven samt skriva `doc/ReadMe.txt` och projektrapporten.
