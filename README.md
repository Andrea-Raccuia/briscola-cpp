# Briscola in C++

A fully playable implementation of Briscola, a classic Italian card game, written in C++ at age 14.

## Features
- Player vs Player mode (PvP)
- Player vs AI mode (PvAI), with a heuristic-based opponent that:
  - Tracks played cards
  - Estimates win probability based on remaining cards
  - Distinguishes between trump (briscola) and non-trump cards in decision making
  - Adapts strategy depending on whether it plays first or second

## How to compile and run
Make sure you have g++ installed, then:
```bash
g++ briscola.cpp -o briscola
./briscola
```

## How to play
- The game uses a standard Italian 40-card deck
- At the start, a trump suit (briscola) is revealed
- Each round, players play one card — highest value or trump wins the trick
- The player with the most points at the end wins

## Card values
| Card | Points |
|------|--------|
| Asso | 11 |
| Tre | 10 |
| Re | 4 |
| Cavallo | 3 |
| Donna | 2 |
| Others | 0 |
