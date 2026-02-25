[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/I_m8kO-e)
# Mesterséges Intelligencia Alapok II. Beadandó

**A táblázat kitöltése kötelező:**

|                     |                    |
| ------------------- | ------------------ |
| Név                 | Orosz Péter     |
| Neptun              | WO02D7             |
| Eltöltött idő (óra) | ~50 ora               |
| Mi volt éredekes?   | Minden             |
| Mi volt unalmas?    | Semmi              |
| Mi volt nehéz?      | \<gestures vaguely\> |

[**A feladat leírása**](feladat.pdf).

# Algoritmus(ok) ismertetése

## I. Fitness Evaulator-ok

Az Fitness Evaulator-ok a következő függvényeket implementálják.

### Rastrigin-függvény

A Rastrigin-függvény többváltozós, de kétváltozós esetben:

$$
f(\mathbf{x}) = A n + \sum_{i=1}^n \left(x_i^2 - A \cos(2\pi x_i)\right),
$$

Globális minimuma $f(0,0)=0$.

### Booth-függvény

$$
f(x,y)=(x + 2y - 7)^2 + (2x + y - 5)^2.
$$

Globális minimuma $f(1,3)=0$.

### Levi-függvény

A Levi-függvény kétváltozós alakja a következő:

$$
f(x,y)=\sin^2(3\pi x)+ (x-1)^2 (1+\sin^2(3\pi y)) + \sin^2(2\pi y) + (y-1)^2(1+\sin^2(2\pi x)).
$$

Globális minimuma $f(1,1)=0$.

## II. Selector-ok

### Rank Selector

```
RankSelector(populáció):
    Rendezd a kromoszómákat növekvő fitness szerint
    p = 0.5  // legjobb egyed kiválasztási valószínűsége
    For i = 0 to populáció mérete - 1:
        Ha i == 0:
            kromoszóma[i].valószínűség = p
        Egyébként:
            kromoszóma[i].valószínűség = p * (1-p)^i
    Visszaadja a populációt a beállított valószínűségekkel
```

### Roulette Wheel Selector

A Roulette Wheel Selector algoritmus a kromoszómák fitness értéke alapján osztja el a kiválasztási valószínűségeket. Minden egyed valószínűsége arányos a saját fitness értékével, azaz $p_i = \frac{fitness_i}{\sum fitness}$, így a jobb egyedek nagyobb eséllyel kerülnek kiválasztásra. Az algoritmusban a valószínűségek kiszámítása után a kromoszómák rendezésre kerülnek.

```
RouletteWheelSelector(populáció):
    fitnessÖsszeg = összes kromoszóma fitnessének összege
    For minden kromoszóma:
        kromoszóma.valószínűség = kromoszóma.fitness / fitnessÖsszeg
    Rendezd a kromoszómákat valószínűség szerint
    Visszaadja a populációt a beállított valószínűségekkel
```

## Diversity and Fitness Rank Selector

Ez az algoritmus a kromoszómák kiválasztási valószínűségét két szempont alapján határozza meg: fitness és diverzitás. Először minden egyed fitness rangját, majd diverzitási rangját (genetikai távolság alapján) számolja ki. A két rang összege adja a végső rangot, amely alapján a kiválasztási valószínűségek kiosztásra kerülnek egy geometriai sorozat szerint. Így a szelekció egyszerre preferálja a jó és a változatos egyedeket, növelve a populáció sokszínűségét és az evolúció hatékonyságát.

```
DiversityAndFitnessRankSelector(populáció):
    Számold ki minden kromoszóma fitness rangját
    Számold ki minden kromoszóma diverzitási rangját (genetikai távolság alapján)
    For minden kromoszóma:
        kombináltRang = fitnessRang + diverzitásRang
    Rendezd a kromoszómákat kombinált rang szerint
    p = 0.5
    For i = 0 to populáció mérete - 1:
        Ha i == 0:
            kromoszóma[i].valószínűség = p
        Egyébként:
            kromoszóma[i].valószínűség = p * (1-p)^i
    Visszaadja a populációt a beállított valószínűségekkel
```

## III. Recombinator-ok

### Multipoint Crossover Recombinator

A Multipoint Crossover egy olyan rekombinációs operátor, amely több ponton osztja fel a szülők genetikai információját. Az algoritmus kiválaszt két szülőt, majd meghatároz több keresztezési pontot a gének között. Ezeken a pontokon váltakozik, hogy éppen melyik szülőtől örökli az utód a gén. Így az utódok genetikai állománya szakaszosan keveredik, növelve a variációt.

```
MultipointCrossover(populáció):
    For minden utód:
        Válassz két szülőt valószínűség alapján
        Határozd meg a keresztezési pontokat
        For minden gén:
            Ha keresztezési pont:
                Váltás a szülők között
            Utód génje = aktuális szülő génje
        Hozzáad utódot az új populációhoz
    Visszaadja az új populációt
```

### Uniform Recombinator

Az Uniform Recombinator minden génnél függetlenül, egy adott valószínűséggel cseréli a szülők génjeit. Két szülő kiválasztása után minden génnél eldől, hogy megtörténik-e a csere. Így az utódok genetikai állománya teljesen egyenletesen keveredik, ami nagy diverzitást eredményez.

```
UniformRecombinator(populáció):
    For minden szülőpár:
        Válassz két szülőt valószínűség alapján
        For minden gén:
            Ha véletlen < csere valószínűség:
                Cseréld a géneket a két utódban
        Helyettesítsd a szülőket az utódokkal
    Visszaadja a rekombinált populációt
```

## IV. Mutator-ok

### Float Mutator

A Float Mutator egy egyszerű mutációs operátor, amely minden génhez egy véletlenszerűen választott értéket ad hozzá egy adott intervallumból. Ez az érték lehet pozitív vagy negatív, így a gén értéke kis lépésekben módosulhat. Az algoritmus minden kromoszóma minden génjén végigmegy, és elvégzi a módosítást, ezzel biztosítva a populáció folyamatos változatosságát.

```
FloatMutator(populáció):
    For minden kromoszóma:
        For minden gén:
            mutáció = véletlen szám [-maxStep, maxStep]
            gén értéke += mutáció
    Visszaadja a mutált populációt
```

## V. Metrics Analizer

A Metrics Analizer feladata, hogy a genetikus algoritmus futása során összegyűjtse és exportálja a populációk legfontosabb statisztikáit. Minden generációról eltárolja a legjobb, legrosszabb és átlagos fitness értékeket, a populáció méretét, valamint az alkalmazott fitness értékelőt és szelekciós algoritmust. Ezeket az adatokat generációnként CSV fájlokba exportálja, így könnyen elemezhetővé válik az evolúció folyamata és a különböző beállítások hatása.

### Metrics Analizer pszeudokód

```
MetricsAnalizer:
    cleanup():
        Törli a metrics mappát
    addGenerationData(populáció, fitnessEvaluator, selector, generációSzám):
        Elmenti a generáció statisztikáit (fitness értékek, populáció méret, stb.)
    exportMetrics(fájlnév):
        Létrehozza a metrics mappát
        Minden generációhoz exportálja az összesített adatokat CSV fájlba
```

## VI. Genetikus algoritmus áttekintés

Minden generációban a következő lépések ismétlődnek:

1. **Fitness értékelés:** Minden kromoszóma kiértékelése a célfüggvény alapján.
2. **Szelekció:** A legjobb egyedek kiválasztása különböző szelekciós módszerekkel.
3. **Rekombináció:** Az egyedek genetikai információjának keverése új utódok létrehozásához.
4. **Mutáció:** Az utódok génjeinek véletlenszerű módosítása a diverzitás fenntartásáért.
5. **Fitness újraértékelés:** A mutált populáció kiértékelése.
6. **Legjobb megoldás mentése:** A legjobb kromoszóma eltárolása.
7. **Metrikák gyűjtése:** A generáció statisztikáinak mentése elemzéshez.

Az algoritmus több generáción keresztül fut, végül visszaadja a legjobb megtalált megoldást és exportálja a futás során gyűjtött metrikákat.

```
GenetikusAlgoritmus(populáció, mutátor, rekombinátor, fitnessEvaluator, selector, generációk, metricsAnalizer):
    metricsAnalizer.reset()
    bestChromosome = legjobb a kezdeti populációban
    For minden generáció:
        Fitness értékelés
        Szelekció
        Rekombináció
        Mutáció
        Fitness újraértékelés
        Legjobb kromoszóma frissítése
        Metrikák gyűjtése
    metricsAnalizer.exportMetrics()
    Visszaadja a legjobb kromoszómát
```

# Futási eredmények

A genetikus algoritmus futása során minden lehetséges paraméter-kombináció eredményei automatikusan exportálásra kerülnek a `metrics` mappába. Ha specifikus eredményekre vagy kíváncsi, itt néhány példát mutatok be, ahol a Booth fitness értékelőt, a Rank Selector-t és az Uniform Recombinator-t alkalmaztam.

Az eredményekből jól látható, hogy általában már a 15. generáció környékén elérhető egy elfogadható megoldás. Ezért érdemes lehet alternatív kilépési feltételeket is bevezetni, például:

- Ha a legjobb kromoszómák fitness értéke generációk között csak egy kis epsilon értékkel változik.
- Ha ismert a legjobb elérhető fitness érték, akkor ehhez viszonyítva egy kis epsilon eltérés elérésekor is leállhat az algoritmus.

Az alábbi ábrák különböző generáció- és populációméret mellett mutatják a fejlődést:

## 5 Generáció - 5 Populáció

![5-5](graphs/5-5.png)

## 10 Generáció - 10 Populáció

![10-10](graphs/10-10.png)

## 20 Generáció - 20 Populáció

![20-20](graphs/20-20.png)

## 50 Generáció - 50 Populáció

![50-50](graphs/50-50.png)

## 100 Generáció - 100 Populáció

![100-100](graphs/100-100.png)

# Rastrigin nagyobb dimenzió esetén

Az előző genetikus algoritmushoz képpen csak annyi eltérés történt hogy egy kromoszóma nem 2 dimenziót, hanem 3, 4, 5, 10 és 100-at. Ezeket összehasonlítva jól látható hogy kis mennyiségű generáció alatt is eltud érni egy jó megoldást a nagyobb populáció miatt. Itt négy különböző rekombinációt hasonlítok össze a 20 generáció, 10 populációban.

## Uniform

![uniform](graphs/20_10_uni_rast.png)

## Multipoint (1)

![multipoint1](graphs/20_10_1_rast.png)

## Multipoint (2)

![multipoint2](graphs/20_10_2_rast.png)

## Multipoint (5)

![multipoint5](graphs/20_10_5_rast.png)

# TSP

## I. Fitness Evaulator

A TSP (Travelling Salesman Problem) fitness értékelő feladata, hogy minden kromoszómához (lehetséges útvonalhoz) kiszámolja az összes város bejárásához szükséges teljes távolságot. Az értékelés során minden kromoszóma város-sorrendjét vesszük, és kiszámoljuk az egymást követő városok közötti távolságokat, beleértve az utolsó városból visszatérést az elsőbe (körút). Az összegzett távolság lesz a kromoszóma fitness értéke: minél kisebb, annál jobb az útvonal. Az algoritmus minden kromoszómára elvégzi ezt a számítást, és visszaadja az értékelt populációt, ahol minden egyedhez tartozik a kiszámolt fitness érték. Ez alapján lehet kiválasztani a legjobb megoldásokat a genetikus algoritmus további lépéseihez.

```
TSPFitnessEvaluator(populáció, városok):
    For minden kromoszóma a populációban:
        totalDistance = 0
        For i = 0 to kromoszóma.cities.size() - 1:
            fromCity = városok[kromoszóma.cities[i]]
            toCity = városok[kromoszóma.cities[(i + 1) % kromoszóma.cities.size()]]
            totalDistance += fromCity.distanceTo(toCity)
        kromoszóma.fitness = totalDistance
    Visszaadja az értékelt populációt
```

## II. Selector

A TSP Selector feladata, hogy a populációból kiválassza a legjobb kromoszómákat a fitness értékek alapján. Az algoritmus először növekvő sorrendbe rendezi a kromoszómákat a fitness értékük szerint (azaz a legkisebb, legjobb érték kerül előre). Ezután minden kromoszómához egy kiválasztási valószínűséget rendel, amely a rangjuk alapján geometriai sorozat szerint csökken. A legjobb kromoszóma kapja a legnagyobb valószínűséget, a többiek pedig egyre kisebbet. Ez biztosítja, hogy a legjobb megoldások nagyobb eséllyel kerülnek kiválasztásra a következő generációhoz.
```
TSPSelector(populáció):
    Rendezd a kromoszómákat növekvő fitness szerint
    p = 0.5
    kromoszóma[0].valószínűség = p
    For i = 1 to populáció mérete - 1:
        Ha i == populáció mérete - 1:
            kromoszóma[i].valószínűség = (1-p)^i
        Egyébként:
            kromoszóma[i].valószínűség = p * (1-p)^i
    Visszaadja a populációt a beállított valószínűségekkel
```

## III. Recombinator

A TSP Recombinator feladata, hogy két szülő kromoszómából új utódot hozzon létre úgy, hogy az utód is érvényes TSP megoldás legyen (minden város pontosan egyszer szerepeljen). Az algoritmus két szülőt választ a szelekciós valószínűségek alapján, majd két keresztezési pontot választ ki véletlenszerűen. A szülő 1-ből kimásolja a városokat a két pont közötti szakaszon, majd a szülő 2-ből a maradék városokat sorrendben, kihagyva a már szereplőket, kitölti az utódba. Így az utód egy kombinált útvonalat kap, amely megőrzi a TSP érvényességet.

```
TSPRecombinator(populáció):
    For minden utód:
        Válassz két szülőt szelekciós valószínűség alapján
        cityCount = szülő.cities.size()
        utód = [-1] * cityCount
        startPos, endPos = véletlen két pozíció [0, cityCount-1]
        Ha startPos > endPos: csere
        For j = startPos to endPos:
            utód[j] = szülő1.cities[j]
        currentPos = (endPos + 1) % cityCount
        For j = 0 to cityCount - 1:
            parent2Pos = (endPos + 1 + j) % cityCount
            cityToAdd = szülő2.cities[parent2Pos]
            Ha cityToAdd nincs benne utódban:
                utód[currentPos] = cityToAdd
                currentPos = (currentPos + 1) % cityCount
        Hozzáad utódot az új populációhoz
    Visszaadja az új populációt
```

## IV. Mutator

A TSP Mutator feladata, hogy a kromoszómákban szereplő városok sorrendjét véletlenszerűen módosítsa, ezzel biztosítva a populáció diverzitását. Az algoritmus minden kromoszómán legalább egy swap mutációt végrehajt: két véletlenszerűen kiválasztott város pozícióját felcseréli. Ezután 50% eséllyel további swap mutációkat hajt végre ugyanazon kromoszómán, amíg a véletlen engedi. Így minden kromoszóma legalább egyszer, de akár többször is módosulhat egy generációban.

```
TSPMutator(populáció):
    For minden kromoszóma a populációban:
        cityCount = kromoszóma.cities.size()
        legalább egyszer:
            Válassz két különböző pozíciót: i, j
            Swap: cseréld fel a városokat a két pozíción
        Amíg véletlen < 0.5:
            Válassz két különböző pozíciót: i, j
            Swap: cseréld fel a városokat a két pozíción
    Visszaadja a mutált populációt
```

# TSP Futási eredmények

A következő problémára futtatam le az algoritmusomat:

Városok: \[(1, 1), (4, 2), (5, 2), (6, 4), (4, 4), (3, 6), (1, 5), (2, 3)\]

Ennél ismert az optimalis megoldas ami: \[0, 1, 2, 3, 4, 5, 6 , 7\]

A problémát lefuttatam: 5, 10, 20, 50 és 100 generációra egy fix 25 db-os populációra. Tökéletes megoldást ritkán eredményeztek, viszont valamelyik ponttól elindultak a megfelelő körön. Például:
 - \[2, 1, 0, 7, 6, 5, 4, 3\]
 - \[2, 3, 4, 5, 6, 7, 0, 1\]

## 5 Generáció - 25 Populáció

![5-25](graphs/5_25_tsp.png)

## 10 Generáció - 25 Populáció

![10-25](graphs/10_25_tsp.png)

## 20 Generáció - 25 Populáció

![20-25](graphs/20_25_tsp.png)

## 50 Generáció - 25 Populáció

![50-25](graphs/50_25_tsp.png)

## 100 Generáció - 25 Populáció

![100-25](graphs/100_25_tsp.png)

## Javítási lehetőségek

Generációnként megtartani a legjobb n darabot és azokat nem mutálni amíg nem találunk jobbakat a helyükre, hiszen az ábrálból jól látszik hogy generációk között sokszor romlott a legjobb útvonal a mutációk miatt.

# AI használata a projektben

Folyamatos használatban volt a GitHub Copilot Pro Visual Studio Code-ba integrálva. Legtöbbször koncepciók magyarázásra használtam amit nem értettem vagy belegabajodtam. Mivel C++-ban készült a program a sok boiler plate kódot magátol felajánlotta, de ezek csak billentyűkoptatésok lettek volna amúgy is. Az algoritmusok írásánál is sokszor próbált felajánlani kódot viszont az esetek jelentős részében (80%+) vagy hülyeséget vagy olyan megoldást ajánlott ami valószínüleg működött volna, de nem azzal a gondolat menettel ahogyan azt órán vettük és próbáltam minnél közelebb maradni ahozz.