# ChatGPRayTrace

Ez egy egyszerű, Visual Studio 2022-vel fordítható C++20 Win32 CPU ray tracer. Nem kell hozzá külső könyvtár, csomagkezelő vagy internet: a program saját 32 bites képkockapufferbe rajzol, majd GDI `StretchDIBits` hívással jeleníti meg az ablakban.

## Mit tud?

- Gömbök és sakktáblás sík kirajzolása
- Lambert diffúz és Phong fényes megvilágítás
- Kemény árnyékok pontfényekből
- Rekurzív tükröződések
- Többszálú CPU renderelés `std::thread` használatával
- WASD kamera mozgatás, minden mozgás után automatikus újrarenderelés

## Legegyszerűbb indítás

1. Telepítsd a **Visual Studio 2022 Community** kiadást.
2. A telepítőben pipáld be ezt a workloadöt: **Desktop development with C++**.
3. Kattints duplán a `build-and-run.bat` fájlra.
4. Ha a Windows rákérdez, engedélyezd a futtatást.
5. A script lefordítja a `Release|x64` verziót, majd elindítja az alkalmazást.

## Indítás Visual Studio-ból

1. Nyisd meg a `ChatGPRayTrace.sln` fájlt Visual Studio 2022-ben.
2. Felül válaszd ki: `Release` és `x64`.
3. Nyomd meg a zöld **Local Windows Debugger** gombot, vagy használd az `F5` billentyűt.
4. Ha csak fordítani szeretnél, válaszd a **Build > Build Solution** menüpontot.

## Használat

- `W`: kamera előre
- `S`: kamera hátra
- `A`: kamera balra
- `D`: kamera jobbra

A renderelési idő, a használt szálak száma és a kamera pozíciója az ablak címsorában látható. Az ablak alján rövid súgó is megjelenik.

## Hibaelhárítás

- **Nem található az MSBuild:** ellenőrizd, hogy a Visual Studio 2022 telepítve van-e, és benne van-e a **Desktop development with C++** workload.
- **Nem indul a .bat fájl:** jobb klikk a `build-and-run.bat` fájlon, majd **Run as administrator** csak akkor, ha a Windows jogosultságot kér.
- **Lassú a renderelés:** indítsd `Release|x64` módban, ne `Debug` módban.
