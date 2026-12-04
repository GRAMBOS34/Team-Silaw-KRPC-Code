# _FOLLOW THE DOCS_

They should be located in `/krpc7th-simulator/docs`

I'm not going to explain how to use WSL here cus I didn't do that lmao.

However, should you run into some issues when building the project, I have added a `build_mods` folder where you can use the files in there to replace the respective file in the simulator directory.

# Cloning the project

Open a terminal and go into your project directory and just run

```
git clone https://github.com/GRAMBOS34/Team-Silaw-KRPC-Code.git
```

I recommend using VS Code since the git integration has a UI and is less of a pain in the ass than keeping a secret token just for you to commit something.

# Issues I had

I've also kept the original scripts just in case.

## _Although I don't exactly know if these are violations to the rules._

That's why if you check the folder you may see that its just the original files.

## 1. Stuck at Step 12/61 of the build

- I figured out that the `PLATFORM_ARG` variable was initialized in the Dockerfile but no value was assigned to it.
- I changed `Dockerfile.krpc-base` to fix that, there should be some comments in there that shows which one
- Change the `Dockerfile.krpc-base` in the simulator directory to the one located in `build_mods`

## 2. Stuck at step 54/61 of the build

- I figured out that the `catkin_make` was running into issues with permissions so I explicitly changed ownership again. idk what the next touch command was for though, i just took it from gemini lmfao
- Change the `Dockerfile.krpc-base` in the simulator directory to the one located in `build_mods`

## 3. It takes a long time

- Yeah it normally does but this only applies to the first build
- Just be glad you don't have to do it nearly 10 times, with each attempt taking nearly an hour, trying to solve issues 😃

# Running the Simulator

Once you have successfully built the project, run `simulation.sh`

```
cd krpc7th-simulator
./simulation.sh
```

And then open a browser and open `https://localhost`

## Note on Running the Simulator

Right now the code uses the C++ code for the bot in `user_template_node.cpp`

You can change it to use the python implementation should you wish when you go to this path:

```
krpc7th-simulator/users/catkin_ws/src/krpc_user/launch/krpc_user.launch
```

# Making Code

Based on the docs, we're limited to editing whatever is in this directory. That's why I'm unsure of whether editing those two files is allowed, especially since I couldn't even get it running.

```
/krpc7th-simulator/users/catkin_ws/src/krpc_user
```

## Using Dev Containers

First, install the dev containers extension in VS Code.

And you may also notice that you don't have a lot of the Python and/or C++ modules. You can fix the error squiggles by opening the working directory in a dev container. The container is already provided and you need only to follow these steps.

1. Install the `Dev Containers` extension on vs code
2. Press `CTRL + SHIFT + P`
3. Find `Dev Containers: Reopen in Container`

You can also just reopen VS Code and a pop-up should show asking if you want to open it in a dev container.

Do you need to do this? Probably not. But if you _really_ need it, it's here.

Honestly the only real use I can see right now for you guys is that we'd have a more uniform coding environment. Just keep in mind that these are the extensions that I personally use.

I also want to add that you can just ignore the problem by turning off the error squiggles for the language you're using. Out of sight, out of mind I guess.

# Commiting Code

Just please don't stage the modified build files when committing

or do that idk tbh we'll see what happens

We should also make a new branch every time we want to add a new feature and then just request a merge when needed so that we don't break everything all at once by accident.

# Language Versions

Please be mindful of the functions you're using in either Python or C++. In the docs, the environment is set up for these versions

| Language | Version Supported | Release Year |
| -------- | ----------------- | ------------ |
| C++      | C++14             | 2014         |
| Python   | Python 3.6.9      | 2019         |

By today's standards, these are ancient so please be mindful.
