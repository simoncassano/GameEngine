# Programmeringsprojekt – CPROG, Programmering i C och C++

Här beskrivs kursens programmeringsprojekt.

## Innehåll

- [Översikt](#översikt)
- [Inlämning](#inlämning)
- [Speciella krav på filstruktur vid inlämning](#speciella-krav-på-filstruktur-vid-inlämning)
- [Speciella krav på kod vid inlämning](#speciella-krav-på-kod-vid-inlämning)
- [Uppgiften](#uppgiften)
- [Beskrivning av tänkt arkitektur för "Spelmotorn"](#beskrivning-av-tänkt-arkitektur-för-spelmotorn)
- [Krav och kriterier på "Spelmotorn"](#krav-och-kriterier-på-spelmotorn)
- [Krav och kriterier på "Spelet" som skall byggas med Spelmotorn](#krav-och-kriterier-på-spelet-som-skall-byggas-med-spelmotorn)

## Översikt

Följande skall i korthet utföras och lämnas in:

1. En **"Spelmotor"** skall byggas enligt kursens krav för BASNIVÅ, med ett eget programmeringsgränssnitt (ett API) som spelprogrammerare skall använda sig av för att kunna skapa en viss typ av Spel (det skall dock gå att skapa olika spel av samma typ med hjälp av 'Spelmotorns' programmeringsgränssnitt.)
2. Ett **"Spel"** som använder sig av ovanstående "Spelmotor" skall byggas med hjälp av "Spelmotorns" programmeringsgränssnitt. "Spelet" får INTE vara en del av "Spelmotorn", utan dessa måste tydligt skiljas åt. Det finns även kurskrav på själva Spelet, så se till att din "Spelmotor" också har stöd för spel med dessa krav.
3. Viss **Dokumentation** (ReadMe-fil) och en **Rapport** (ifylld Rapportmall) över programmeringsprojektet enligt kursens krav, skall också lämnas in tillsammans med ovanstående.

> **Tänk på;** att det finns krav på både "Spelmotorn" och på "Tillämpningsprogrammet" (Spelet), för att bli godkänd så behöver du alltså bli godkänd på båda dessa delar!
>
> **OBS.** För att bli godkänd på "Spelmotorn" behöver ENDAST Spelmotorns krav för BASNIVÅ vara uppfyllda, du behöver alltså INTE följa kraven för frivilliga TILLÄGGSNIVÅER! Högre TILLÄGGSNIVÅ ger alltså INTE högre betyg ...men, det kan vara personligt utmanande.
>
> **Tänk också på;** att tydligt visa vad som tillhör "Spelmotorn" och vad som tillhör "Spelet"! (detta tydliggörande kan utformas på olika sätt.)

Denna uppgift är en obligatorisk inlämningsuppgift på kursen "CPROG, Programmering i C och C++", och kan endast ge betyget Godkänd/Rest/Underkänd.

Uppgiften ska lösas enskilt eller i grupper om högst tre personer.

Innan du sätter igång, så ska du anmäla dig till en grupp i Daisy, gruppnumret i Daisy blir ditt gruppnummer. Detta gäller även om du är en 1-person-grupp.

**OBS.** Det är viktigt att uppgiften lämnas in innan de angivna tiderna, annars rättas inte uppgiften förrän nästa rättningsomgång.

## Inlämning

Inlämningen görs i denna kursmodul i NEXTiLearn, under rubriken "[Programmeringsprojekt, Projektinlämning](https://nextilearn.dsv.su.se/mod/assign/view.php?id=48467)".

Det som ska lämnas in ska vara ett ZIP-arkiv innehållande källkods-filer och övriga datafiler mm som ingår i lösningen[^1], samt en RAPPORT-fil som PDF, och en kortfattad Dokumentation ("ReadMe").

(anm. det kan hända att delar av det textuella innehållet överlappar mellan de båda text-dokumenten, du kan då exempelvis kopiera delar ur ReadMe-filen och klistra in det under lämplig rubrik i Rapport-filen).

### RAPPORT-fil

Varje BASKRAV för uppgiften måste "checkas av" och kommenteras, enligt bifogad mall (RAPPORT). Om avsteg gjorts från inlämningskraven på Filstruktur, så måste också detta motiveras och beskrivas i rapporten.

### DOKUMENTATION ("ReadMe.txt")

Syftet med dokumentationen är att underlätta granskning och testning av ert programmeringsprojekt. Dokumentationen är en "ReadMe.txt"-fil som innehåller två delar:

1. en **INSTRUKTION** för hur programmeringsprojektet skall byggas och köras, vilka förutsättningar som måste vara uppfyllda, sökvägar till resursfiler (bildfiler/ljudfiler/typsnitt mm), samt
2. en **TESTBESKRIVNING** vad en spelare förväntas göra i spelet, hur figurernas rörelser kontrolleras, mm (bakgrunden till 2, är att det inte alltid är så självklart hur Spelet faktiskt relevant testkörs, t.ex. hur spelaren får poäng mm).

### Inlämningskommentar

Som inlämningskommentar till inlämningen i NEXTiLearn SKA gruppnummer, gruppmedlemmarnas namn skrivas.

### Komplettering

Om den inlämnade lösningen inte uppfyller kraven för godkänt (KOM IHÅG; för "Spelmotorn" gäller endast kraven för BASNIVÅ), så får man betyget REST och kan komplettera inluppen inom angiven tid. Detta kan upprepas två gånger, om lösningen fortfarande inte uppfyller kraven för godkänt efter tredje inlämningen blir inluppen underkänd och en ny inlupp ska lösas nästa gång kursen går.

[^1]: OBS: INGA DLL:er och SDL-bibliotek skall skickas med. Om den rekommenderade utvecklingsmiljön använts, så zippa ihop hela katalogen med filstruktur på ert programmeringsprojekt, inkl. din katalog '.vscode' och din fil 'Makefile', och bifoga vid inlämning.

## Speciella krav på filstruktur vid inlämning

Anledningen till detta krav, är att underlätta rättning och byggande i olika utvecklingsmiljöer. Projektet kommer att slutgranskas i Visual Studio Code och byggas med 'make', så använd följande filstruktur vid inlämning av projektet och säkerställ att byggandet fungerar i denna utvecklingsmiljö innan inlämning.

`project.zip`

```text
project/
├── .vscode/ (om VSCode använts)
├── Makefile (om programmet byggs med "make")
├── doc/ (för gruppens Dokumentation (ReadMe), Rapporten!")
├── build/
│   └── debug/ (ditt kompilerade körbara program!)
├── include/ (för dina header-filer, ".h")
│   └── Constants.h ('gResPath', dina sökvägar till 'resources/')
├── lib/ (Om du använder egna bibliotek, så lägg dessa här)
├── resources/ (ex. bilder,typsnitt,ljud, du kan komplettera med fler)
│   ├── fonts/
│   ├── images/
│   └── sounds/
└── src/ (för alla dina ".cpp"-filer du vill använda i kompileringen)
```

## Speciella krav på kod vid inlämning

Det skall finnas en global konstant `gResPath` som innehåller en sökväg till projektets resursfiler, dvs. katalogen `resources/`. Med hjälp av denna skall det också definieras sökvägar till alla enskilda resursfiler som används i programmet. Alla dessa sökvägar skall vara samlade i anslutning till varandra så att de är lätta att hitta, studera gärna exemplet från kursens projektmall `main_SDL3_2_image.cpp` i katalogen `_exempelfiler/`. Anledningen till detta, är i första hand för att underlätta rättning och byggande i olika utvecklingsmiljöer.

Exempel:

- Försök använda relativa sökvägar till resurskatalogen, om möjligt, ex.

  ```cpp
  const std::string gResPath { "./resources/" };
  ```

- Sökvägen till de enskilda resursfilerna skall också definieras:

  ```cpp
  const std::string spaceship_str { gResPath + "images/spaceship.jpg" };
  ```

- Sökvägarna skall vara samlade i anslutning till varandra:

  ```cpp
  const std::string gResPath { "./resources/" };
  const std::string spaceship_str { gResPath + "images/spaceship.jpg" };
  const std::string spaceshipSound_str { gResPath + "sounds/spaceshipSound.wav" };
  const std::string spaceFont_str { gResPath + "fonts/MoonSerif.ttf" };
  ```

- Använd konstanterna när du anger sökvägen till en resursfil, ex.,

  ```cpp
  addPlayer( spaceship_str );
  ```

  istället för:

  ```cpp
  addPlayer( "C:/myproject/images/spaceship.jpg" );
  ```

Om det körbara programmet har olösbara problem med att hitta resursfilerna, så är det tillåtet att kopiera (inte flytta) hela katalogen `resources/` till katalogen `build/debug`, eventuellt måste då sökvägen till denna ändras (gäller framförallt vid användning av SDL2).

## Uppgiften

Uppgiften består av två separata delar; en **generell del**, som går ut på att designa och implementera en liten spelmotor[^2] för 2D-spel av den typ som beskrivs längre ner på denna sida, och därefter en **specifik del**, som går ut på att visa hur spelmotorn kan användas genom att skapa ett Spel (ett tillämpningsprogram) med hjälp av din spelmotors programmeringsgränssnitt (ett API). För att "spelmotorn" skall anses vara "generell" så måste denna kunna stödja fler än endast ett specifikt Spel, dvs. lägsta kravet på spelmotorn är att det går att bygga minst två olika spel-implementationer av liknande speltyp, att ENDAST byta ut grafiken mellan två möjliga spel räknas INTE som två olika spel.

Dessa två delar har olika kravlistor, för att bli godkänd så behöver du alltså bli godkänd på båda dessa delar!

> **OBS(1).** Endast spelmotorns krav för BASNIVÅ måste vara uppfyllda för att din 'Spelmotor'-del skall anses uppfylla kraven, du behöver alltså INTE följa kraven för frivilliga TILLÄGGSNIVÅER!
>
> **OBS(2)!** att det "viktiga" i denna uppgift är framförallt den generella Spelmotorn, ett API, medan Spelet mest är ett test-/exempelprogram för Spelmotorn och dess API.

Uppgiften är mycket öppen: du får själv bestämma både designen av spelmotorn och själva spelet. När det gäller designen och implementeringen av spelmotorn är det tänkt att exemplet från Föreläsningsmodulen 7 "Ett större exempel ...", kan ge en vägledning, dessutom beskrivs grovt en möjlig arkitektur nedan.

[^2]: Det har framförts kritik mot att vi kallar det här lilla projektet för en spelmotor eftersom spelmotorer är normalt programsystem av en helt annan magnitud av storlek och komplexitet. Jag hittar dock inget bättre ord för beskrivningen av den generella delen av programmeringsprojektet.

## Beskrivning av tänkt arkitektur för "Spelmotorn"

(Tänk på att beskrivningen inkluderar både tänkta beskrivningar från BASNIVÅ och frivilliga TILLÄGGSNIVÅER, för att skapa en helhetsbeskrivning av en möjlig arkitektur för Spelmotorn! Kraven för BASNIVÅ presenteras i efterföljande rubrik "[Krav och kriterier på 'Spelmotorn'](#krav-och-kriterier-på-spelmotorn)")

Det är tänkt att spelmotorn som består av ett antal klasser, har en klass, säg `GameEngine`, som implementerar (och döljer från spelprogrammeraren) SDL:s händelseloop, en annan klass kan vara rot-klass i en klasshierarki för alla "sprite"-klasser. En sprite i ett spelprogram är en tvådimensionell figur som eventuellt kan röra sig över skärmen, av sig själv eller styrd av användaren. Ett Sprite-objekt representeras på skärmen av (åtminstone) en bild och man måste kunna rita ut Sprite:ns bild. Dessutom kan det behövas hjälpklasser och hjälpfunktioner för att underlätta spelprogrammeringen.

Eventuellt kan Sprite-hierarkin bestå av endast en rot-klass i den generella delen (om du inte hittar lämpliga generella specialiseringar av Sprite-klassen) och överlåta åt den specifika speldelen att skapa lämpliga subklasser.

Hos GameEngine ska man kunna installera sina Sprite-objekt och sedan begära att "händelseloopen" körs igång, varefter Sprite-objekten börjar agera på skärmen.

Man ska även kunna ta bort Sprite-objekt (som av någon anledning försvunnit ur spelet, alltså att borttagande av Sprites ska vara implementerat i spelmotorn även om denna funktionalitet inte skulle behövas i det specifika spelet där ni testar spelmotorn.)

För samtliga Tilläggsnivåer ska man även kunna ange antalet frames per second (FPS) d.v.s. hur många varv i loopen som (högst) ska köras per sekund (det innebär att man eventuellt behöver fördröja loopen om det visar sig att den går för snabbt).

Till skillnad från föreläsningsexempel ska GameEngine-loopen inte endast vänta på händelser (användarens handlingar som tangentnedtryckningar, musrörelser eller mus-knapptryckningar) utan ge en takt i vilken Sprite-objekten ska agera. För varje varv i loopen, efter att ha kontrollerat om det finns några användargenererade händelser och i så fall ha tagit hand om dem, ska man gå igenom alla installerade Sprite-objekt och anropa en medlemsfunktion (ofta kallas en sådan medlemsfunktion `tick`) som uppdaterar deras tillstånd (t.ex. ändrar positionen om objektet rör sig o.s.v.). Denna funktion bör ta som argument något som ger Sprite-objekten åtkomst till omvärlden, så att de kan interagera med omvärlden (t.ex. samlingen av andra Sprite-objekt eller själva GameEngine-objektet). Det är meningen att tillämpningar (de specifika spelen) ska kunna överskugga denna medlemsfunktion i sina egna subklasser till Sprite eller dess subklasser.

I fortsättningen kallar jag loopen för **spelloop** istället för händelseloop.

I inlämningsuppgiften är det tänkt att spelloopen agerar på följande sätt:

1. (för Tilläggsnivå C och högre) om det finns användargenererade händelser så kollas om händelsen är ett kortkommando – i så fall anropas motsvarande funktion annars skickas händelsen vidare till Sprite-objekten
2. Sprite-objekten gås igenom och deras tick-funktion anropas (uppdatering sker)
3. Sprite-objekten gås igenom och ritas upp på skärmen (i det uppdaterade tillståndet)
4. tiden kontrolleras och eventuell fördröjning framkallas

I sin interaktion med omvärlden bör Sprite-objekt kunna kontrollera om de har kolliderat med något (t.ex. med andra Sprite-objekt) (kollisionsdetektering). Detta kan inte programmeras in i den generella delen (det är alltför spelspecifikt) men det ska förberedas: det ska finnas funktioner (eller medlemsfunktioner hos någon klass) som kan kontrollera om ett Sprite-objekt har kolliderat med ett annat. Hur finmaskig denna kontroll ska göras beror på vilken ambitionsnivå gruppen har, för Basnivå och Tilläggsnivå lägre än A räcker det med kontroll av de omgivande rektanglar, för Tilläggsnivå A ska kontrollen göras på pixelnivå.

## Krav och kriterier på "Spelmotorn"

Det är ett krav att den färdiga lösningen ska bestå av en mer generell del ("Spelmotorn") och en mer specifik del (ditt Spel), dessa båda delar bör tydligt skiljas åt i ditt eget program.

Spelmotorn ska vara utformad så att man enkelt och utan att behöva modifiera koden för spelmotorn kan skapa andra spel (dock kan spelen vara av samma typ).

Nedan följer kraven som ställs på den generella delen ("Spelmotorn"), det finns även krav på det "Spel" som ska skapas för att testa spelmotorn, dessa beskrivs längre ner på sidan. Båda dessa "krav-listor" måste vara uppfyllda för att bli godkänd på uppgiften.

För att få godkänt på den generella delen, måste endast nedanstående krav för BASNIVÅ vara uppfyllda.

Tilläggsnivåerna är helt frivilliga, och bygger på varandra, så för att uppfylla Tilläggsnivå C, så måste även Tilläggsnivå D vara uppfylld. Idén med Tilläggsnivåer är endast till för att var och en ska kunna utmana sig själv, och välja problem efter ambitionsnivå. Om du exempelvis redan implementerat en lösning som uppfyller kraven för Tilläggsnivå D, och det finns tid över, så utmana dig själv och försök utöka dina egna krav med nästa Tilläggsnivå.

### BASNIVÅ (obligatoriskt)

För BASNIVÅ gäller följande krav:

- programmet ska kodas i C++ och använda grafikbiblioteket SDL
- objektorienterad programmering ska användas: programmet ska vara uppdelat i klasser med användning av OO-tekniker som inkapsling, arv och polymorfism
- tillämpningsprogrammeraren ska skyddas mot att göra svårupptäckta fel som att använda värdesemantik för objekt av polymorfa klasser
- det ska finnas en gemensam basklass (t.ex. Sprite) för alla figurer, denna basklass ska vara förberedd för att vara en rotklass i en klasshierarki (om tillämpningsprogrammet önskar göra subklasser till den)
- inkapsling: datamedlemmar ska vara privata om inte väldigt speciella skäl föreligger
- det ska inte finnas något minnesläckage, du ska se till att dynamiskt allokerat minne städas bort
- spelmotorn ska kunna ta emot input (tangentbordshändelser, mushändelser) och reagera på dem enligt tillämpningsprogrammets önskemål, eller vidarebefordra dem till tillämpningens objekt
- enkel kollisionsdetektering: man ska kunna kolla om den omgivande rektangeln för en Sprite har kolliderat med den omgivande rektangeln för en annan Sprite
- programmet ska gå att kompilera och vara körbart på en dator under både Linux, MacOS och MS Windows (alltså inga plattformspecifika konstruktioner) med SDL, SDL_ttf och SDL_image (Om man absolut vill programmera med andra bibliotek kan man få dispens från detta krav men det kräver en överenskommelse med kursansvarig.)

### Tilläggsnivå D (frivilligt tillägg)

För Tilläggsnivå D tillkommer följande krav:

- man ska kunna ange en högsta "frame rate" (antalet frames per sekund)
- det ska finnas olika typer av Sprites i en klasshierarki i den generella delen, det kan t.ex. vara rörliga Sprites (för figurer som flyttar sig själva och där man kan ange hur mycket de ska flytta sig i x- resp. y-led per tick) och orörliga Sprites. Objekt av dessa klasser ska endast kunna skapas dynamiskt och värdesemantik ska vara förbjuden för dem

### Tilläggsnivå C (frivilligt tillägg)

För Tilläggsnivå C gäller samma krav som för D och även följande krav:

- en av subklasser till Sprite ska kunna vara en animerad figur, representerad internt antingen med flera bilder som växlar efter ett angivet antal tick eller med en "sprite sheet"
- spelmotorn ska vara förberedd för att tillämpningen vill installera kortkommandon (enkla tangenttryckningar). Tillämpningen ska kunna ange en tangent och en "call back"-funktion som ska anropas då denna tangent har tryckts ner

### Tilläggsnivå B (frivilligt tillägg)

För Tilläggsnivå B gäller samma krav som för C och även följande:

- spelmotorn ska vara förberedd för hantering av spelnivåer (levels). Tillämpningar ska kunna skapa flera olika "scener" bestående av olika Sprite-objekt och bakgrundsbilder och lätt växla mellan dem
- kortkommandon (tangenttryckningar) ska kunna knytas även till medlemsfunktioner i angivna objekt (förutom till fria funktioner). Det ska vara lätt för tillämpningen att ange antingen en funktionspekare till en fri funktion eller kombinationen av en objektpekare och en funktionsmedlemspekare tillsammans med tangenten
- det ska finnas en grafisk komponent (Sprite-subklass?) som ska kunna användas som ett inmatningsfält för text, som tillämpningen kan använda för textinmatning (t.ex. namn på spelaren för en highscore-lista). Det behöver inte (men får gärna) finnas editeringsmöjligheter för inmatningsfältet.

### Tilläggsnivå A (frivilligt tillägg)

För Tilläggsnivå A gäller samma krav som för B och dessutom:

- kollisionsdetektering ska göras på pixelnivå, med hänsyn tagen till genomskinliga pixlar
- spelmotorn ska implementera viss funktionalitet hos en fysikmotor, nämligen att rörliga Sprites kan påverkas av en gravitation samt ska kunna studsa mot varandra vid kollision osv. Sprites ska ha en viss elasticitet som påverkar deras studsbeteende.

## Krav och kriterier på "Spelet" som skall byggas med Spelmotorn

Spelet består troligen av ett antal klasser, som inte tillhör Spelmotorn, markera gärna med en kommentar ovanför var och en av dessa klassdefinitioner om det är en tänkt 'Spelklass'. Spelklasser bör inte inkludera SDL header-filer därför att Spelmotorn skall försöka 'gömma' dessa för spelprogrammeraren, därför bör till exempel inte heller filen som innehåller funktionen `main` inkludera SDL-headerfiler.

Du ska själv välja vilket spel du vill skapa i din spelmotor. Det ska dock vara av typen arkadspel d.v.s. ett tvådimensionellt spel med rörliga figurer ("sprites") av vilka en styrs av användaren. Klassiska spel som SpaceInvaders, Breakout och PacMan, eller plattformsspel som Mario och Sonic är exempel på sådana spel. Här är några länkar som kan ge inspiration:

- <http://www.2dplay.com/>
- <https://www.old-games.com/games/arcade-action>
- <http://en.wikipedia.org/wiki/Space_Invaders>
- <http://en.wikipedia.org/wiki/Breakout_(arcade_game)>
- <http://en.wikipedia.org/wiki/Arkanoid>
- <http://en.wikipedia.org/wiki/Pac_man>

Spelet skall ha följande egenskaper (krav):

- Spelet ska simulera en värld som innehåller olika typer av objekt. Objekten ska ha olika beteenden och röra sig i världen och agera på olika sätt när de möter andra objekt.
- Det måste finnas minst två olika typer av objekt och det ska finnas flera instanser av minst en av dessa, t.ex. ett spelarobjekt och många instanser av fiendeobjekt.
- Ett beteende som måste finnas med är att figurerna ska röra sig över skärmen. Rörelsen kan följa ett mönster och/eller vara slumpmässig.
- Det räcker att grafiken är tvådimensionell (för enkelhetens skull).
- Världen (spelplanen) kan antas vara lika stor som fönstret (du kan göra en större spelplan med panorering, men det blir lite krångligare).
- En figur ska styras av spelaren, med tangentbordet eller med musen. Du kan även göra ett spel där man spelar två stycken genom att dela på tangentbordet (varje spelare använder olika tangenter). Då styr man var sin figur.
- Det ska hända olika saker när objekten möter varandra, de ska påverka varandra på något sätt, t.ex. kan ett av objekten tas bort, eller så kan objekten förvandlas på något sätt, eller så kan ett nytt objekt skapas. Ett exempel på att skapa/ta bort objekt är när man i "Space Invaders" trycker på skjuta-knappen, t.ex en musknapp, då avfyras ett laserskott och skottet blir då en ny figur som skapas och placeras i världen, på en position vid laserkanonens mynning. Skottet rör sig framåt (uppåt) och om det träffar ett fiendeskepp tas både skottet och skeppet bort, om skottet kommer utanför spelplanen, dvs det missar, tas endast skottet bort.

---

*Last modified: Monday, 02 November 2026, 11:31*
