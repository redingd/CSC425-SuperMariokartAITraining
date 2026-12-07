# TEAM MEMBER INFORMATION
David Reding

Matthew Steinke

# PROJECT DESCRIPTION
The goal of this project is to build and train an AI program how to play the game Super Mariokart for the SNES. This project takes heavy inspiration in its approach from Peter Whidden's project on training an AI how to play Pokemon Red for the Gameboy.

# HOW TO SET UP AND RUN THE PROJECT
 1. Go to the SNES9x GitHub and clone the whole repository (see External Resources for repository link).
    
 2. Download the contents of this GitHub repository.

 3. The updated9xFiles contain changes to some of the snes9x files, just swap them out.

 4. Stick the integration folder in the main folder of the cloned snes9x repository.

 5. Open the project through the snes9xw.sln in the win32 folder using Visual Studio 2022 or newer.
     - If using Visual Studio 2026, make sure you have the 2022 settings downloaded in 2026.

 6. Using debug mode, hit run.
   
 7. Follow those instructions.
     - You must provide your own ROM of the game. 

# EXTERNAL RESOURCES
## Extra Resources Needed to Run the Project
A legally obtained ROM of Super Mariokart for the SNES.

The SNES9x GitHub repository, built off of the original SNES9x emulator, is needed to run the program.

  Repository link: https://github.com/snes9xgit/snes9x
  
  Original emulator download link: https://www.emulator-zone.com/snes/snes9x

 Visual Studio 2022 is needed to run the program.

  Download link: https://visualstudio.microsoft.com/vs/older-downloads/#visual-studio-2022-and-other-products

## Resources Used for Research/Reference
Google Gemini chatbot was used to help plan the project; we used it to lay out steps and different approaches we could take to building our AI.

Peter Whidden's project on training AI to play Pokemon Red was used as inspiration for how we plan to build our own repository for our project. His project's GitHub repository can be found here: https://github.com/PWhiddy/PokemonRedExperiments.git

Further information on how Whidden's project runs and was made can be found here: https://youtu.be/DcYLT37ImBY?si=DxQH7USIPTWupoFl

Another project that trains a PPO agent to play Super Mariokart, written in Python instead of C++, was used as a reference. The repository of that project can be found here: https://github.com/arvganesh/super-mario-kart-ppo.git

stanley.ec02.pdf is also used as a research resource.
