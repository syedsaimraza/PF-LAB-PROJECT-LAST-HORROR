# The Last Exit
A 2D flashlight horror game in C++ and raylib. Catch 5 ghosts hiding in the dark within 40 seconds.

![Title screen](screenshots/1_title.png)
![The flashlight finds a ghost](screenshots/2_flashlight.png)
![Jump scare](screenshots/3_jumpscare.png)
![Hunting the next ghost](screenshots/4_hunting.png)
![You escaped](screenshots/5_win.png)
![They got you](screenshots/6_lose.png)

## How to play
- ENTER starts or restarts. The mouse is your flashlight.
- Ghosts creep slowly in the dark and freeze in your light. Click one to catch it.
- A wrong click costs 2 seconds. You have 3 lives.

## Run (inside this folder, raylib installed)
Windows (MSYS2 UCRT64):
```
g++ main.cpp -o game.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\game.exe
```
Linux:
```
g++ main.cpp -o game -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./game
```

## Team
| Name | ID | GitHub |
|---|---|---|
| Muhammad Hamza Zia | 260201003 | [Hamza-Ziaa](https://github.com/Hamza-Ziaa) |
| Syed Saim Raza | 260201088 | [syedsaimraza](https://github.com/syedsaimraza) |
| Areeba Rehman | 260201053 | [areeba-rehmann](https://github.com/areeba-rehmann) |

## Sound
A scream and a low computer-generated hum. No musical instruments.
