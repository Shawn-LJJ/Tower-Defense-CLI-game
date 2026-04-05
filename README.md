# Simple Tower Defense Game CLI

A simple command-line based tower defense turn-based game where the player has to build defenses with their limited currency to defend enemies from advancing into the back end. This is my first project to be built using C++, hence the project will not heavily utilise any of the intermediate/advanced C++ tools since I am still learning about the language. And yes, the game idea is heavily inspired by Plants Vs Zombies (PVZ), and was meant to revive an old project I tried to create back in 2022 but abandoned due to the complexity.

## Features

If you had played PVZ in the past, the core idea of the game is the same: You are given a currency (which shall be called gold) to build defenses, kill the enemies to stop them from destroying your defenses and reaching to the end. The battlefield itself will be between 5 and 9 lanes wide, and can be adjusted on the game settings. As the game progresses, you will encounter more difficult enemies and in larger quantity, so you will need to build more defenses and better defenses. Build more gold miners to earn more golds each round!

The game is implemented as a turn-based game where you can build or upgrade your defense in a turn, and ending the turn will result the actions being performed (such as enemies moving, defenses/enemies performing an attack, etc). The game currently features a few variety of defenses, and enemies with unique features.

Here are some of the buildings that you can build and explanation:

| **Building names** |                        **Description**                       |                                     **Unique feature**                                     |
|:------------------:|:------------------------------------------------------------:|:------------------------------------------------------------------------------------------:|
|       Cannon       |                  Shoots at the closest enemy                 |                                 Basic defense, nothing else                                |
|        Wall        |       Blocks enemy and give your defenses time to kill       |                             Has high health and cheap to build                             |
|       Bunker       |  Blocks enemy and can also deal damage within a short range  |          Higher health than the wall and can also shoot but weaker than the cannon         |
|       Mortar       | Deal splash damage at the enemy with higher damage and range |            Has splash damage, which can damage anything within the 1 tile radius           |
|     Scattershot    |             Deal splash damage behind the targets            |                      Deals extra damage a few tiles behind the target                      |
|        Mine        |   One time use mine that kills anything when right in front  | Deals extremely high damage for once, and has splash damage mechanics as mortar, for cheap |

And here are some of the enemies that you can encounter:

|   **Enemy names**  |                                       **Description**                                      |                                    **Unique feature**                                   |
|:------------------:|:------------------------------------------------------------------------------------------:|:---------------------------------------------------------------------------------------:|
|       Zombie       |        Slowly walks to the end and destroy anything on its way, albeit not so deadly       |                                Basic enemy, nothing else                                |
|      Werewolf      |                      Moves faster than the zombie but slightly weaker                      |                           Moves 2 times faster than the zombie                          |
|    Archer zombie   | Instead of dealing damage right in front of the buildings, archer zombie shoots at a range |                                Has 3 tiles shooting range                               |
|    Runner zombie   |                             Moves much faster than the Werewolf                            |                           Moves 3 times faster than the zombie                          |
|    Witch zombie    |          Summons enemies continuously until it is defeated or has not enough space         | Spawns two Werewolfs every turn in front of the Witch as long as there are enough space |
|   Armoured zombie  |                Wears a thick armour to allow the enemy to absorb more damage               |                                   Has very high health                                  |
| Crossbow zombie    |                A more deadlier weapon than an archer and it came more built                |              Moves faster, and has higher damage and health than the archer             |
| Warhammer zombie   |              Swings the Warhammer to deal devastating damage to the buildings              |           Deals massive melee damage to buildings and has decently high health          |
| Firecracker zombie |   Shoots explosive firecrackers at the building and deal splash damage at a longer range   |                    Has 5 tiles shooting range and deals splash damage                   |
| Cyborg zombie      |      The ultimate zombie in its cybernetic form, or is it even a zombie at this point?     |                      Has extreme health and deals big melee damage                      |

This is only the first iteration of the game, it is not necessary balance, and has some features that are not fully implemented yet. 

## Future iteration

Once I have understood how the language operate, I might expand on this project further to include new mechanics (such as upgrading buildings and encountering higher level enemies), and allowing the game to be saved if the game loop gets really long. Eventually I will move on to graphics programming and potentially implement this project with a GUI using OpenGL.

## Project technical information

This project was built with C++23 in mind, and it makes use of some features that are only available from C++17 onwards. CMake is used to build the project and is compiled using GCC 15. And the project is only tested on the Linux platform. So far, the project ran just fine, I am not aware of any issues if it arises on other platforms or with other compilers.