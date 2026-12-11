# Tank Attack

A 3D tank combat game where survival depends on movement, aiming, positioning, and eliminating every enemy on the battlefield.


## 🚧 Project Status

**Early Development — Prototype / Study Phase**

Tank Attack is currently in its early development stages. The project is being built incrementally as a practical study of C++, Unreal Engine 5, and mathematics applied to 3D game development.

The current focus is on implementing and understanding the core movement, aiming, and projectile positioning systems before moving on to actual combat mechanics.

## 🚀 About the Project

In **Tank Attack**, you control a war tank and must navigate through the battlefield while avoiding enemy attacks and surviving against other hostile tanks.

Your objective is to eliminate every enemy tank on the map to complete the level. Stay alert, manage your positioning, and use the environment to your advantage — one mistake can be fatal!

## 🎯 Gameplay

- **Tank Movement:** Navigate the battlefield and control your tank.
- **Aiming System:** Aim using the controller's analog sticks.
- **Enemy AI:** Enemy tanks detect the player when they get within a certain range and aim in the player's direction.
- **Tank Combat:** Engage hostile tanks and survive their attacks.
- **Level Progression:** Eliminate all enemy tanks to complete the level.

*Note: Combat mechanics, including projectile firing and damage, are still under development.*

## ✅ Current Implementation

The following systems have already been implemented in the current prototype:

- **Player Movement:** The player can move the tank around the map.
- **Analog-Based Aiming:** The aiming direction is calculated based on the controller's analog stick input.
- **Projectile Spawn Position:** The system correctly calculates the position where the player's projectile should originate.
- **Enemy Detection:** Enemy tanks can detect the player when they enter a defined proximity range.
- **Enemy Aiming:** When the player is nearby, enemy tanks aim in their direction.
- **Enemy Projectile Positioning:** The system also correctly calculates the position where enemy projectiles should originate.

## 🗺️ Development Roadmap

The next development steps focus on completing the projectile and combat systems:

- [ ] **Projectile Firing:** Implement projectile spawning and movement toward the calculated target position.
- [ ] **Projectile Trajectory:** Ensure projectiles travel in the intended direction.
- [ ] **Collision Detection:** Implement collision handling between projectiles and game objects.
- [ ] **Damage System:** Apply damage when projectiles successfully hit tanks.
- [ ] **Combat Mechanics:** Integrate projectile firing and damage into the player and enemy gameplay loops.
- [ ] **Enemy AI Improvements:** Expand enemy behavior and combat decision-making.

## 🛠️ Technologies & Concepts

- **Unreal Engine 5:** Game engine used to develop the 3D environment, gameplay systems, and overall game experience.
- **C++:** Used to implement gameplay mechanics, game logic, and object behavior.
- **3D Mathematics:** Practical application of mathematical concepts commonly used in game development:
  - **Vectors:** Representing positions, directions, velocities, and movement in 3D space.
  - **Matrices:** Understanding and applying transformations in 3D environments.
  - **Quaternions:** Handling 3D rotations and orientation.
  - **Coordinate Systems:** Working with local, world, and relative coordinate spaces.

## 📚 Project Goals

This project is a hands-on learning experience focused on deepening my understanding of game programming and the underlying concepts behind 3D game development.

The main goals are:

- Improve my C++ programming skills through practical game development.
- Explore Unreal Engine 5 features, tools, and architectural concepts.
- Understand how mathematical concepts are applied to real-world game mechanics.
- Gain a deeper understanding of 3D transformations, rotations, and coordinate systems.
- Explore the relationship between gameplay programming and the engine's underlying systems.

## 🖼️ Gameplay Showcase

https://github.com/user-attachments/assets/46befccf-9864-44af-8cef-00ddd957b5ca


