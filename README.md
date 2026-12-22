# Rock Paper Scissors – Arduino

A first-to-5 Rock Paper Scissors game against the Arduino, built and simulated in Tinkercad Circuits. You play through the Serial Monitor. A 16x2 LCD shows the menu and each round's result, and two 7-segment displays keep score.

![Circuit](images/circuit.png)

**▶ Try it in your browser:** [Tinkercad simulation](https://www.tinkercad.com/things/7To6a9xlSwM-rockpaperscissors)

## How to play
1. Start the simulation and open the **Serial Monitor**.
2. Type `1` (Rock), `2` (Paper) or `3` (Scissors) and press Enter.
3. The Arduino picks a random move. The LCD shows who won the round, and the winner's 7-segment display goes up by one.
4. The first player to 5 points wins. The LCD shows **Game Over!**, then a new game starts.

## Hardware
| Component | Qty | Notes |
|---|---|---|
| Arduino Uno R3 | 1 | |
| 16x2 LCD with I2C backpack | 1 | Address `32` (0x20) in Tinkercad |
| 7-segment display (common cathode) | 2 | Player score and opponent score |
| Resistor | 2 | Current limiting, one per display |
| Breadboard and jumper wires | | |

### Pin mapping
| Segment | Player display | Opponent display |
|---|---|---|
| A | 12 | A2 |
| B | 13 | A3 |
| C | 7 | 3 |
| D | 8 | 4 |
| E | 9 | 5 |
| F | 11 | A1 |
| G | 10 | 6 |

The decimal point (DP) isn't used. The LCD connects over I2C (SDA/SCL).

## How the code works
- **`numList`** is a lookup table holding the A–G segment states for the digits 0–5, so no digit is hard-coded.
- **`setScore()`** loops over the player's or opponent's pin array and writes the pattern for the current score.
- **`printResult()`** shows the round result ("You win with paper", "Opponent wins with rock", "Tie!") on the LCD.
- **`resetGame()`** clears the scores and sets both displays to 0 at the start of each game.
- The opponent's move comes from `rand()`, seeded with `analogRead(0)` so each game plays differently.

## Running it
Open the Tinkercad link above, click **Start Simulation**, and use the Serial Monitor.

## Author
Safwan Zahid. Written December 2022.
