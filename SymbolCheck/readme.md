## Symbols Check

Tool check checks that test file uses only symbols from specified wildcard list. 
Usefull when need to double check that all Chinese or Japanese hieroglyph are already available in font.

### Input

**List of parameters:**
- **wildcard**: text file that contains list of symbols. 
    - Expected format is UTF-16 
- **textfile**: text file with message that nees to be verified against the symbols list
    - Expected format is UTF-16 

Example
```
SymbolCheck.exe -wildcard Z:\Pender_Main\delta\raw\pender\ui\warfare_fonts\CHIWildcard.txt -loc Z:\Pender_Main\delta\ue3\WarGame\Localization\CHI\warfaregame.chi
```

### Output

Not yet defined. 





Test ***version*** of markdown file

- item2
- as a
    - sd;kvmdfb

## Mermaid 

```mermaid
pie title Netfix
    "Time spent looking for movie": 76
    "Time spent wathcing movie": 24 

```

Text uns between.

```mermaid
graph LR
    A[Class A] -- Testing -->B((Cirle))
    A --> C(Round rect)
    B --> D{Rombus}
    C --> D
```


:smiley:

```c++
void P(int& Out)
{
}
```