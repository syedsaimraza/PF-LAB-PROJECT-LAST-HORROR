// THE LAST EXIT - catch 5 ghosts in the dark before 40 seconds end
#include "raylib.h"   // pictures, mouse, keyboard and sound
#include <cmath>      // sinf(), for the heartbeat effect
#include <ctime>      // time(), for new random numbers each run

// ===== THINGS THE GAME REMEMBERS =====
float gx[5], gy[5];          // position of each ghost (middle of the ghost)
float dx[5];                 // side movement of each ghost
bool found[5];               // true when that ghost is caught
Texture2D room, pic[5];      // background and 5 ghost pictures
Sound scream, hum;           // scream and low horror hum (no instruments)
int score, lives, scare;     // ghosts caught, lives left, jump scare timer
int last;                    // which ghost jumps at the screen
float timeLeft;              // seconds remaining
bool started = false;        // false = we are on the title screen

// ===== HIDE ONE GHOST =====
// The screen is split into 5 columns. Ghost i hides only in column i,
// so two ghosts can never sit on top of each other.
void Hide(int i)
{
    gx[i] = 80 + i * 230 + GetRandomValue(0, 80);   // random x inside its column
    gy[i] = GetRandomValue(140, 400);               // random height
    dx[i] = 0.15f;                                  // very slow sway
}

// ===== START A NEW ROUND =====
void NewGame()
{
    for (int i = 0; i < 5; i++)      // do this for all 5 ghosts
    {
        found[i] = false;            // not caught yet
        Hide(i);                     // give it a hiding place
    }
    score = 0;
    lives = 3;
    scare = 0;
    timeLeft = 40;
    started = true;                  // leave the title screen
}

// ===== DRAW ONE GHOST =====
// x, y = middle of the picture, height = size, visible = 0 (hidden) to 1 (solid)
void DrawGhost(int i, float x, float y, float height, float visible)
{
    float size = height / pic[i].height;                           // shrink or grow
    Vector2 corner = {x - pic[i].width * size / 2, y - height / 2};   // top left corner
    DrawTextureEx(pic[i], corner, 0, size, Fade(WHITE, visible));
}

// ===== JUMP SCARE =====
void JumpScare(int i)
{
    last = i;              // remember which ghost
    scare = 50;            // show it for 50 frames (less than 1 second)
    PlaySound(scream);
}

// ===== GAME LOGIC (runs 60 times every second) =====
void Update(Vector2 mouse)
{
    timeLeft -= GetFrameTime();                               // countdown
    bool click = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);     // was the button just pressed?
    bool hit = false;                                         // did we catch something?

    for (int i = 0; i < 5; i++)
    {
        if (found[i]) continue;                               // skip caught ghosts

        // LOGIC: ghosts fear light. They move only when the light is away.
        if (!CheckCollisionPointCircle(mouse, {gx[i], gy[i]}, 120))
        {
            gx[i] += dx[i];                                   // sway sideways
            gy[i] += 0.08f;                                   // creep slowly towards you
        }
        float left = 80 + i * 230;                            // where its column starts
        if (gx[i] < left || gx[i] > left + 80) dx[i] = -dx[i];   // turn back at column edges

        // LOGIC: a ghost that creeps too low has reached you
        if (gy[i] > 540)
        {
            lives--;
            JumpScare(i);
            Hide(i);
        }

        // LOGIC: click inside the ghost's box (45 wide, 90 tall) to catch it
        if (click && CheckCollisionPointRec(mouse, {gx[i] - 22, gy[i] - 45, 45, 90}))
        {
            found[i] = true;
            hit = true;
            score++;
            JumpScare(i);
        }
    }

    if (click && !hit) timeLeft -= 2;                         // PENALTY for a wrong click
}

// ===== DRAW EVERYTHING =====
void Draw(Vector2 mouse, bool playing)
{
    DrawTexture(room, 0, 0, WHITE);                           // the dungeon

    if (started)
    {
        for (int i = 0; i < 5; i++)                           // hidden ghosts are faint shadows
            if (!found[i]) DrawGhost(i, gx[i], gy[i], 90, 0.6f);

        // FLASHLIGHT: 5 rings, each darker than the last, then darkness all around
        float dark = 0.97f;
        if (GetRandomValue(1, 90) == 1) dark = 1;             // sudden flicker
        for (int i = 0; i < 5; i++)
            DrawRing(mouse, 90 + i * 16, 106 + i * 16, 0, 360, 60, Fade(BLACK, dark * (i + 1) / 6));
        DrawRing(mouse, 170, 2000, 0, 360, 90, Fade(BLACK, dark));

        bool danger = false;
        for (int i = 0; i < 5; i++)
        {
            if (found[i]) DrawGhost(i, gx[i], gy[i], 90, 1);  // caught ghosts stay visible
            else if (gy[i] > 470 || CheckCollisionPointCircle(mouse, {gx[i], gy[i]}, 180)) danger = true;
        }

        // HEARTBEAT: red border pulses when a ghost is close, faster in the last 10 seconds
        float speed = timeLeft < 10 ? 12 : 4;
        if (danger) DrawRectangleLinesEx({0, 0, 1152, 648}, 20, Fade(RED, 0.2f + 0.15f * sinf(GetTime() * speed)));

        DrawText(TextFormat("Ghosts %d/5", score), 40, 30, 30, RAYWHITE);
        DrawText(TextFormat("Time %.0f", timeLeft > 0 ? timeLeft : 0), 510, 30, 36, timeLeft < 10 ? RED : RAYWHITE);
        for (int i = 0; i < lives; i++) DrawCircle(1020 + i * 40, 46, 12, RED);   // lives
    }

    if (scare > 0)                                            // JUMP SCARE: huge shaking ghost
    {
        DrawRectangle(0, 0, 1152, 648, Fade(BLACK, 0.85f));
        DrawRectangle(0, 0, 1152, 648, Fade(RED, 0.25f));
        DrawGhost(last, 576 + GetRandomValue(-12, 12), 340, 660, 1);
    }
    else if (!playing)                                        // TITLE, WIN or LOSE screen
    {
        bool won = started && score == 5;
        DrawRectangle(0, 0, 1152, 648, Fade(BLACK, 0.55f));
        if (!won) DrawGhost(4, 920, 350, 560, 0.55f);         // a ghost watching you

        const char* title = "THE LAST EXIT";
        if (started) title = won ? "YOU ESCAPED!" : "THEY GOT YOU...";
        DrawText(title, 90, 170, 76, won ? GOLD : RED);
        DrawText("Something is hiding in the dark.", 90, 290, 30, RAYWHITE);
        DrawText("Catch 5 ghosts in 40 seconds.", 90, 340, 26, LIGHTGRAY);
        DrawText("They freeze in your light. Wrong click: -2 sec.", 90, 378, 26, LIGHTGRAY);
        DrawText("Press ENTER", 90, 460, 36, GOLD);
    }
}

// ===== THE PROGRAM STARTS HERE =====
int main()
{
    InitWindow(1152, 648, "The Last Exit");       // open the window
    InitAudioDevice();                            // turn sound on
    SetTargetFPS(60);                             // 60 frames per second
    SetRandomSeed(time(NULL));                    // different hiding places each run
    HideCursor();                                 // the flashlight replaces the arrow

    room = LoadTexture("assets/dungeon.png");     // load pictures and sounds
    for (int i = 0; i < 5; i++) pic[i] = LoadTexture(TextFormat("assets/ghost%d.png", i + 1));
    scream = LoadSound("assets/scream.wav");
    hum = LoadSound("assets/drone.wav");

    while (!WindowShouldClose())                  // THE GAME LOOP
    {
        if (!IsSoundPlaying(hum)) PlaySound(hum); // repeat the hum
        Vector2 mouse = GetMousePosition();
        bool playing = started && score < 5 && lives > 0 && timeLeft > 0;

        if (scare > 0) scare--;                   // game pauses during a jump scare
        else if (playing) Update(mouse);
        else if (IsKeyPressed(KEY_ENTER)) NewGame();

        BeginDrawing();
        Draw(mouse, playing);
        EndDrawing();
    }

    for (int i = 0; i < 5; i++) UnloadTexture(pic[i]);   // free memory
    UnloadTexture(room);
    UnloadSound(scream);
    UnloadSound(hum);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
