# Cyclic Web

Dependency-free Canvas 2D port of Rinesh Thomas’s Cyclic. Hold touch, mouse, or Space to extend the orb and release to retract. Reimplements the 2012 snapshot's rotating defender, five lives, and respawning cubes. The browser edition uses new vector art, tuned pacing, and synthesized effects. Store purchases, Game Center, and later iOS-only systems are not part of this port. Scores are saved only in the current browser.

Serve this directory using any static HTTP server. `sim.mjs` is independent of the browser and owns gameplay state. `game.mjs` implements fixed-step animation, drawing, controls, and browser storage.

