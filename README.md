# Simple Tower Defense Game CLI

A simple command-line based tower defense turn-based game where the player has to build defenses with their limited currency to defend enemies from advancing into the back end. This is my first project to be built using C++, hence the project will not heavily utilise any of the intermediate/advanced C++ tools since I am still learning about the language. And yes, the game idea is heavily inspired by Plants Vs Zombies (PVZ), and was meant to revive an old project I tried to create back in 2022 but abandoned due to the complexity.

## Features

If you had played PVZ in the past, the core idea of the game is the same: You are given a currency (which shall be called gold) to build defenses, kill the enemies to earn more gold and stop them from destroying your defenses and reaching to the end. The battlefield itself will be between 5 and 10 lanes wide, based on the game settings. As the game progresses, you will encounter more difficult enemies and in larger quantity, so you will need to build more defenses and upgrade them as well. More challenging enemies will drop more gold to build better defenses.

The game is implemented as a turn-based game where you can build or upgrade your defense in a turn, and ending the turn will result the actions being performed (such as enemies moving, defenses/enemies performing an attack, etc). The game currently features a wide variety of defenses, non-defensive buildings, and enemies with unique features. 

## Future iteration

Once I have understood how the language operate, I might expand on this project further to include new mechanics, and allowing the game to be saved if the game loop gets really long. Eventually I will move on to graphics programming and potentially implement this project with a GUI using OpenGL.