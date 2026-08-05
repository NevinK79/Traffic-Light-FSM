# Traffic Light Controller — MSPM0G3507

A Moore finite-state-machine (FSM) traffic light controller for a two-street intersection (South & West), built in C on the MSPM0G3507 LaunchPad. The controller reads three sensor inputs (South, West, Pedestrian) and drives nine LED outputs using a linked data structure stored in ROM — no conditional branches in the FSM engine itself.

## Hardware I/O

The MSPM0 drives two 3-light traffic signals (Red/Yellow/Green) for South and West traffic, reads Walk/South/West sensor inputs, and controls the onboard tri-color LED for the pedestrian walk signal (PB22, PB27, PB26 — Blue/Green/Red).

### Inputs — 3 positive-logic switches
- **South Sensor** — held while car(s) waiting on South road
- **West Sensor** — held while car(s) waiting on West road
- **Pedestrian Sensor** — held while pedestrian(s) waiting to cross

### Outputs — 9 LEDs
- **South lights**: Red / Yellow / Green
- **West lights**: Red / Yellow / Green
- **Walk light** (onboard tri-color LED): White = Walk, Red = Don't Walk

## Behavior

- **Idle**: safe default pattern (one road green, other red, don't-walk lit)
- **1 input active**: served continuously, safe green → yellow → all-red → next transitions
- **2 inputs active**: served alternately (round-robin)
- **3 inputs active**: served sequentially in order `South → Walk → West → ...`
- **All-red buffer** inserted between yellow→green, yellow→walk, and walk→green transitions to prevent conflicts
- **Walk exit sequence**: `White → Red → Off → Red → Off → Red` (don't-walk flashes at least twice before going solid)

## FSM Design

Implemented as a Moore machine with ~10–30 states, each with:
- an 8-bit output byte (drives all 9 LEDs)
- a wait time
- 8 next-state pointers (one per input combination of South/West/Walk)

The state graph is encoded as a linked data structure in ROM; the FSM engine itself is a single unconditional loop that reads the current state's output, waits, reads the input, and follows the corresponding next-state pointer — no `if`/`while`/`switch` logic needed to determine transitions.

## Software Structure

| Function | Purpose |
|---|---|
| `Traffic_Init` | Configure GPIO pins for switches and LEDs |
| `Traffic_In` | Read the 3 switch inputs |
| `Traffic_Out` | Write the 9-bit LED pattern to the ports |
| FSM engine | Walk the linked state structure: output → wait → read input → transition |

## Testing Process

1. **LED test** (`main2`) — cycles each of the 6 traffic LEDs individually to verify wiring
2. **Switch test** (`main3`) — reads and prints switch states to the terminal
3. **FSM sequence test** (`main4`) — runs the FSM with inputs hard-coded to "all active" to verify the South/Walk/West cycling order
4. **Full system** (`main5`) — live hardware demo with real switches and LEDs

## Reference Datasheets
- [B3F-1059 switch](http://users.ece.utexas.edu/~valvano/Datasheets/B3F-1059.pdf)
- [LEDHLMP-4700 LED](http://users.ece.utexas.edu/~valvano/Datasheets/LEDHLMP-4700.pdf)
- [ULN2003A Darlington driver](https://users.ece.utexas.edu/~valvano/mspm0/uln2003a.pdf)
