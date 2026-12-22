<p align="center">
  <img src="Assets/logo-removebg-preview.png" width="300" alt="Burger Blitz logo">
</p>

# Burger Blitz

A solo / 2-player arcade game made in C during my first trimester at DigiPen
(team of 5, 2024).

Eat burgers to keep your hunger bar from running out. Golden burgers give you buffs,
rotten ones hit you with debuffs. Fill your mana bar and you can use your character's
special ability, like the Racoon's 4-second stun on the other player.

![Gameplay](screenshot-gameplay.png)
![Character select](screenshot-characters.png)

## My part
I was the top contributor (44 of 102 commits), mostly on the core gameplay code.
- Rewrote the collision system
- Built character abilities and made them reset properly after they wear off
- Made scores reset between games and fixed the ending
- Added most of the character sprites and eating animations

## Built with
C

## How to run
1. Clone the repo and open `UI.sln` in Visual Studio
2. Set the build to **Release** and **x64**
3. Press **Ctrl + F5**
