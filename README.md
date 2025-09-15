# BoardGame-Simulator
This project implements a modular simulation of a turn-based board game in C++. The program tracks player positions, validates moves, updates the game state, and ensures the rules are consistently enforced. It can load initial game configurations and sequences of moves from input files, producing reproducible outputs for analysis and testing.

Beyond simply simulating gameplay, the project demonstrates how careful class design supports scalability. Each major component — the board, players, and rules — is encapsulated in its own class, allowing the logic to be extended or modified without disrupting the rest of the codebase. Automated input/output tests allow quick verification of correctness and provide confidence when iterating on features.

This project highlights not just programming fundamentals, but also how to translate abstract rule sets into deterministic software models. It serves as an example of bridging theoretical game logic with concrete, testable implementations.
