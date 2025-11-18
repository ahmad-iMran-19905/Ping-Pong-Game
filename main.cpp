#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <raylib.h>

using namespace std;

//Structure 1-Butoon
//2-Player
// Rectangle is Predefined
struct Button 
{ 
    Rectangle rect; string text; Color color; 
 };

struct Player 
{
    string username;
    int highScore;
};

//Global Function
#define STATE_MENU     0
#define STATE_LOGIN    1
#define STATE_SIGNUP   2
#define STATE_PLAY     3
#define STATE_SCORE    4

int currentState = STATE_MENU;
string currentUsername = "";
int currentScore = 0;
const int MAX_PLAYERS = 10;
Player players[MAX_PLAYERS];

//File Handling 
//Reading from file and saving it into the arr of players
int LoadAndSortPlayers(Player arr[], int maxCount) {
    ifstream fin("players.dat", ios::binary);
    if (!fin) return 0;

    char name[32];
    int score = 0;
    int count = 0;

    while (fin.read((char*)name, sizeof(name)) && fin.read((char*)&score, sizeof(score))) {
        arr[count].username = string(name);
        arr[count].highScore = score;
        count++;
        if (count >= maxCount) break;
    }
    fin.close();

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].highScore < arr[j + 1].highScore)
                swap(arr[j], arr[j + 1]);
        }
    }
    return count;
}
// saving the Current players high score into the it scores variable 
//then write the file again in the sorted form 
void SavePlayerToFile(string username, int score) {
    Player arr[MAX_PLAYERS];
    int count = LoadAndSortPlayers(arr, MAX_PLAYERS);
    bool found = false;

    for(int i = 0; i < count; i++) {
        if(arr[i].username == username) {
            found = true;
              if(score > arr[i].highScore)
                 arr[i].highScore = score;
            break;
        }
    }

    if(!found && count < MAX_PLAYERS) {
        arr[count].username = username;
        arr[count].highScore = score;
        count++;
    }

    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if(arr[j].highScore < arr[j + 1].highScore)
                swap(arr[j], arr[j + 1]);
        }
    }

    ofstream fout("players.dat", ios::binary | ios::trunc);
    if(!fout) return;
    for(int i = 0; i < count; i++) {
        char name[32];
        strncpy(name, arr[i].username.c_str(), 31);
        name[31] = '\0';
        fout.write((char*)name, sizeof(name));
        fout.write((char*)&arr[i].highScore, sizeof(int));
    }
    fout.close();
}

//Reset Function ->Reset Every value to its default value 
void resset(int h,int w,float &c_x,float &c_y,float &c_r,bool &status,float &c_speed_x,float &c_speed_y,int &score) {
    c_x=w/2; c_y=h/2; c_r=20;
    c_speed_x=4; c_speed_y=4;
    score=0; status=true;
}
// CheckFunction is used to move rectangle paddles vertically between boundry y=(35,Height of the Console)
void checkfunction(Rectangle &r,int h) {
    if (IsKeyDown(KEY_UP) && r.y>35) 
        r.y -= 16.0f;
    if (IsKeyDown(KEY_DOWN) && r.y+r.height<h) 
        r.y += 16.0f;
}

// mov Function Do
//1-Change the speed of the ball
//2-Change direction of the ball  y component 
//3-Game Over Logic
//4-Check collision between the Rectangle Paddles and ball using a predefined Function
void mov(float &c_x, float &c_y, float &c_speed_x, float &c_speed_y, float c_r, int Width, int Height, Rectangle &rectleft, Rectangle &rectright, int &score,bool &status) {
    c_x += c_speed_x;
    c_y += c_speed_y;

    if(c_y>=Height-5 || c_y<45)
         c_speed_y *= -1;

    if(c_x>Width || c_x<0) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("GAME OVER ", 100, 100, 100, RAYWHITE);
        DrawText("Enter R for Restart And Q for Quit from game", 200, 200, 20, RAYWHITE);
         DrawRectangleRec(rectleft,(Color){0, 0, 0, 255});
        DrawRectangleRec(rectright,(Color){0, 0, 0, 255});

        if (IsKeyPressed(KEY_Q)) status=false;
        if(IsKeyPressed(KEY_R)) resset(Height,Width,c_x,c_y,c_r,status,c_speed_x,c_speed_y,score);
    }

    if (CheckCollisionCircleRec({c_x, c_y}, c_r, rectleft) && c_speed_x < 0) { 
        c_speed_x *= -1; 
        score += 1;
    }
    if (CheckCollisionCircleRec({c_x, c_y}, c_r, rectright) && c_speed_x > 0) { 
        c_speed_x *= -1;
        score += 1;
    }
}
// play Function:
//1-resoonsible for game loop 
//2-drawing of Rectangle paddle and circle 
//3- movement of paddles 
//4-displaying store 
void Play(int Height,int Width,Rectangle &rectleft, Rectangle& rectright,float &c_x,float &c_y,float& c_r,bool &status,float &c_speed_x,float &c_speed_y,int &score)
 {
      Color c_color={255, 165, 0, 255};
    while (status && !WindowShouldClose()) {
        if(c_speed_x>0) checkfunction(rectright,Height);
        else checkfunction(rectleft,Height);

        BeginDrawing();
        ClearBackground((Color){75, 0, 130, 255});
        DrawRectangleRec(rectleft,(Color){0, 191, 255, 255});
        DrawRectangleRec(rectright,(Color){0, 191, 255, 255});
        DrawCircle(c_x,c_y,c_r,c_color);

        mov(c_x,c_y,c_speed_x,c_speed_y,c_r,Width,Height,rectleft,rectright,score,status);

        DrawText(TextFormat("Score=%i",score), 10, 7, 20, (Color){255, 255, 255, 255});
        DrawLine(0,27,Width,27,BLACK);
        DrawLine(0,28,Width,28,BLACK);
        EndDrawing();
    }

    // to write the current score into array and then in file
    extern string currentUsername;
    if(currentUsername!="") SavePlayerToFile(currentUsername, score);
}

// Check for mouse click using predefined function 
bool ButtonClicked(Button &btn) {
    Vector2 mousePoint = GetMousePosition();
    return CheckCollisionPointRec(mousePoint, btn.rect) && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);
}

// Drawing of Button Defined by Struct 
void DrawButton(Button &btn) {
    DrawRectangleRec(btn.rect, btn.color);
    int textWidth = MeasureText(btn.text.c_str(), 20);
    int textHeight = 20;
    int textX = btn.rect.x + (btn.rect.width - textWidth)/2;
    int textY = btn.rect.y + (btn.rect.height - textHeight)/2;
    DrawText(btn.text.c_str(), textX, textY, 20, BLACK);
}


// main Function Begins Here


int main() {
    
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raylib Multi-Window Menu System");
    SetTargetFPS(60);

    Button loginBtn     = {{300, 150, 200, 50}, "Login",(Color){0, 191, 255, 255}}; // setting each button colur to blue 
    Button signupBtn    = {{300, 220, 200, 50}, "Sign Up", (Color){0, 191, 255, 255}};
    Button playBtn      = {{300, 360, 200, 50}, "Play Game", (Color){0, 191, 255, 255}};
    Button scoreBtn     = {{300, 290, 200, 50}, "Highest Score", (Color){0, 191, 255, 255}};
    Button backBtn      = {{10, 10, 100, 40}, "Back", (Color){0, 191, 255, 255}};

    char usernameInput[32]="";
    int usernameCharCount=0;

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground((Color) {0, 128, 128});

        //start menu
if(currentState==STATE_MENU) {
  
    DrawText("MAIN MENU", SCREEN_WIDTH/2 - 120, 40, 40, (Color){255, 105, 180, 255});

    loginBtn.rect.y = 150;
    signupBtn.rect.y = 220;
    scoreBtn.rect.y = 290;
    playBtn.rect.y = 360;

    if(currentUsername=="") {
        DrawText("Please Login First!", SCREEN_WIDTH/2 - 100, 100, 20, (Color){255, 165, 0, 255});

        DrawButton(loginBtn);
        DrawButton(signupBtn);
        DrawButton(scoreBtn);

        if(ButtonClicked(loginBtn)) currentState=STATE_LOGIN;
        if(ButtonClicked(signupBtn)) currentState=STATE_SIGNUP;
        if(ButtonClicked(scoreBtn)) currentState=STATE_SCORE;
    }
    else {  
        DrawText(("Welcome, "+currentUsername).c_str(), SCREEN_WIDTH/2 - 100, 130, 30, (Color){250, 128, 114, 255});

        DrawButton(playBtn);
        DrawButton(scoreBtn);

        Button logoutBtn={{SCREEN_WIDTH/2-100,430,200,50},"Logout",(Color){0, 191, 255, 255}};
        DrawButton(logoutBtn);

        if(ButtonClicked(playBtn)) currentState=STATE_PLAY;
        if(ButtonClicked(scoreBtn)) currentState=STATE_SCORE;
        if(ButtonClicked(logoutBtn)) {currentUsername=""; currentScore=0; currentState=STATE_MENU;}
    }
}

//login logic
else if(currentState==STATE_LOGIN) {
    DrawText("LOGIN", 350, 80, 40, (Color){255, 255, 255, 255});
    DrawText("Enter username:", 250, 200, 20, (Color){255, 255, 255, 255});
    DrawRectangle(450,200,200,30,(Color){0, 0, 128, 255});
    DrawText(usernameInput,455,205,20,(Color){255, 255, 255, 255});

    int key=GetCharPressed();
    while(key>0) { 
        if(usernameCharCount<31){
            usernameInput[usernameCharCount++] = (char)key;
            usernameInput[usernameCharCount]='\0';
        } 
        key=GetCharPressed();
    }

    if(IsKeyPressed(KEY_BACKSPACE) && usernameCharCount>0)
        usernameInput[--usernameCharCount]='\0';

    DrawButton(backBtn);
    if(ButtonClicked(backBtn)){
        usernameInput[0]='\0';
        usernameCharCount=0;
        currentState=STATE_MENU;
    }

    if(IsKeyPressed(KEY_ENTER) && usernameCharCount>0) {
        currentUsername = string(usernameInput);
        SavePlayerToFile(currentUsername,0); 
        usernameInput[0]='\0'; 
        usernameCharCount=0;
        currentState=STATE_MENU;
    }
}
// singn up logic 
else if(currentState==STATE_SIGNUP) {
    DrawText("SIGN UP",330,80,40,(Color){255, 255, 255, 255});
    DrawText("Enter username:",250,200,20,(Color){255, 255, 255, 255});
    DrawRectangle(450,200,200,30,(Color){0, 0, 128, 255});
    DrawText(usernameInput,455,205,20,(Color){255, 255, 255, 255});
    DrawButton(backBtn);

    int key=GetCharPressed();
    while(key>0){
        if(usernameCharCount<31){
            usernameInput[usernameCharCount++] = (char)key;
            usernameInput[usernameCharCount]='\0';
        }
        key=GetCharPressed();
    }

    if(IsKeyPressed(KEY_BACKSPACE) && usernameCharCount>0)
        usernameInput[--usernameCharCount]='\0';

    if(ButtonClicked(backBtn)){
        usernameInput[0]='\0';
        usernameCharCount=0;
        currentState=STATE_MENU;
    }

    if(IsKeyPressed(KEY_ENTER) && usernameCharCount>0){
        currentUsername=string(usernameInput);
        SavePlayerToFile(currentUsername,0);
        usernameInput[0]='\0';
        usernameCharCount=0;
        currentState=STATE_MENU;
    }
}

// play button  Logic 
else if(currentState==STATE_PLAY) {
    const int Height = 600, Width = 800;
    const float x = 30.0f, y = 30.0f, r_width = 50.0f/2.0f, r_height = 120.0f;
    float c_x=Width/2, c_y=Height/2, c_r=20;
    float c_speed_x=4, c_speed_y=4;
    int score=0;
    Rectangle rectleft = { x, y, r_width, r_height };
    Rectangle rectright = { Width-x-30.0, y, r_width, r_height };
    bool status=true;
    Play(Height,Width,rectleft,rectright,c_x,c_y,c_r,status,c_speed_x,c_speed_y,score);
    currentState=STATE_MENU;
}
//top 5 highscore logic 
else if(currentState==STATE_SCORE) {
    LoadAndSortPlayers(players, MAX_PLAYERS);
    DrawText("HIGHEST SCORES", 250, 50, 40, ORANGE);
    int yPos=150;
    for(int i=0; i<5 && i<MAX_PLAYERS; i++) {
        DrawText((players[i].username+" : "+to_string(players[i].highScore)).c_str(),300,yPos,30,(Color){255, 255, 255, 255});
        yPos+=40;
    }
    DrawButton(backBtn);
    if(ButtonClicked(backBtn)) currentState=STATE_MENU;
}

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

