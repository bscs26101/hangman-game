#include "raylib.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <cmath>

using namespace std;

// ===================== FRESH MINT & SUNNY ORANGE THEME =====================
const Color MINT_LIGHT   = { 218, 238, 200, 255 }; // Center Soft Pastel Mint
const Color MINT_WAVE    = { 176, 218, 142, 255 }; // Outer Sage/Apple Green Wave
const Color CARD_CREAM   = { 251, 254, 247, 255 }; // Clean Warm Cream Card
const Color TILE_MINT    = { 233, 246, 221, 255 }; // Soft Mint Input/Letter Tile
const Color LEAF_GREEN   = {  72, 168,  28, 255 }; // Primary Leaf Green
const Color LEAF_HOVER   = {  92, 192,  42, 255 }; // Bright Hover Green
const Color LEAF_DARK    = {  42, 112,  14, 255 }; // 3D Green Lip & Border
const Color SUN_ORANGE   = { 246, 146,  24, 255 }; // Sunny Tangerine Orange
const Color ORANGE_HOVER = { 255, 170,  52, 255 }; // Bright Hover Orange
const Color ORANGE_DARK  = { 194,  98,   8, 255 }; // 3D Orange Lip
const Color OUTLINE_DARK = {  26,  68,  14, 255 }; // Deep Forest Green Outline
const Color TXT_DARK     = {  30,  78,  18, 255 }; // Crisp Dark Forest Text
const Color TXT_MUTED    = {  88, 138,  68, 255 }; // Soft Sage Subtitle Text
const Color TXT_WHITE    = { 255, 255, 255, 255 };
const Color CORAL_RED    = { 238,  76,  76, 255 }; // Playful Coral Red
const Color RED_DARK     = { 175,  38,  38, 255 };
const Color SKIN_COL     = { 255, 220, 182, 255 };
const Color SWEAT_BLUE   = {  72, 185, 245, 255 };
const Color TONGUE_PINK  = { 255, 110, 145, 255 };

// ===================== PATRICK HAND TYPOGRAPHY =====================
Font gameFont;
bool customFontLoaded = false;
const float FONT_SPACING = 1.2f;

void LoadPatrickHandFont() {
    const char* fontPaths[] = {
        "PatrickHand-Regular.ttf",       // Primary Patrick Hand font (Google Fonts)
        "PatrickHand.ttf",
        "font.ttf",
        "C:/Windows/Fonts/segoepr.ttf",  // Neat everyday handwriting fallback
        "C:/Windows/Fonts/segoepb.ttf",
        "C:/Windows/Fonts/comic.ttf"
    };

    for (int i = 0; i < 6; i++) {
        if (FileExists(fontPaths[i])) {
            gameFont = LoadFontEx(fontPaths[i], 96, 0, 0);
            GenTextureMipmaps(&gameFont.texture);
            SetTextureFilter(gameFont.texture, TEXTURE_FILTER_TRILINEAR);
            customFontLoaded = true;
            return;
        }
    }
    gameFont = GetFontDefault();
}

// ===================== GAME SCREENS =====================
enum Screen {
    SCR_MENU,
    SCR_CATEGORY,
    SCR_MODE_SELECT,
    SCR_SECRET_INPUT,
    SCR_COMP_PICK,
    SCR_PLAY,
    SCR_COMP_PLAY,
    SCR_STATS,
    SCR_QUIT_CONFIRM
};

// ===================== GLOBAL GAME DATA =====================
Screen currentScreen = SCR_MENU;
bool shouldExit = false;

string read_arr[100];
int word_count = 0;

// Stats (saved in saveFile.txt)
int played = 0;
int win = 0;
int streak = 0;
int bestStreak = 0;
int topScores[5] = { 0, 0, 0, 0, 0 };

// Current Match Data
int selectedCategory = 1;
string categoryName = "Food";
int playSource = 1;
int guessMode = 1;
bool fromComputerMode = false;
bool secretForComputer = false;

string secretWord = "";
string shownWord = "";
bool usedLetters[26] = {};
string wrongLettersStr = "";
int wrongCount = 0;
string feedbackMsg = "Pick a letter or click HINT!";
Color feedbackColor = LEAF_GREEN;
bool gameOver = false;
bool playerWon = false;
int lastScoreEarned = 0;

string inputText = "";
string inputError = "";

string compCand[100];
int compCandCount = 0;
bool compGuessed[26] = {};
float compTimer = 0.0f;
string compStatus = "Computer is thinking...";
bool compDone = false;

// ===================== NEAT HANDWRITING UI HELPERS =====================

void DrawOutlinedText(const char* text, float x, float y, float fontSize, Color color, Color outline = OUTLINE_DARK) {
    DrawTextEx(gameFont, text, { x + 2.0f, y + 2.5f }, fontSize, FONT_SPACING, outline);
    DrawTextEx(gameFont, text, { x - 1.0f, y - 1.0f }, fontSize, FONT_SPACING, outline);
    DrawTextEx(gameFont, text, { x + 1.0f, y - 1.0f }, fontSize, FONT_SPACING, outline);
    DrawTextEx(gameFont, text, { x - 1.0f, y + 1.0f }, fontSize, FONT_SPACING, outline);
    DrawTextEx(gameFont, text, { x, y }, fontSize, FONT_SPACING, color);
}

void DrawCenteredOutlined(const char* text, float centerX, float y, float fontSize, Color color, Color outline = OUTLINE_DARK) {
    Vector2 size = MeasureTextEx(gameFont, text, fontSize, FONT_SPACING);
    DrawOutlinedText(text, centerX - size.x / 2.0f, y, fontSize, color, outline);
}

void DrawCleanText(const char* text, float x, float y, float fontSize, Color color) {
    DrawTextEx(gameFont, text, { x, y }, fontSize, FONT_SPACING, color);
}

void DrawCenteredClean(const char* text, float centerX, float y, float fontSize, Color color) {
    Vector2 size = MeasureTextEx(gameFont, text, fontSize, FONT_SPACING);
    DrawTextEx(gameFont, text, { centerX - size.x / 2.0f, y }, fontSize, FONT_SPACING, color);
}

void DrawCard(Rectangle r, Color fill, Color border, float roundness = 0.16f) {
    Rectangle shadow = { r.x, r.y + 6, r.width, r.height };
    DrawRectangleRounded(shadow, roundness, 8, { 120, 168, 92, 180 });

    Rectangle outer = { r.x - 3, r.y - 3, r.width + 6, r.height + 6 };
    DrawRectangleRounded(outer, roundness, 8, border);
    DrawRectangleRounded(r, roundness, 8, fill);
}

bool GuiButton(Rectangle r, const char* text, Color normalCol, Color hoverCol, Color lipCol, float fontSize = 23) {
    Vector2 mouse = GetMousePosition();
    bool hover = CheckCollisionPointRec(mouse, r);

    Rectangle drawRec = r;
    if (hover) drawRec.y -= 2;

    Color fill = hover ? hoverCol : normalCol;

    // 3D Bottom Lip
    Rectangle lipRec = { drawRec.x, drawRec.y + 5, drawRec.width, drawRec.height };
    DrawRectangleRounded(lipRec, 0.28f, 8, lipCol);

    // Outer Outline + Button Body
    Rectangle outline = { drawRec.x - 2, drawRec.y - 2, drawRec.width + 4, drawRec.height + 4 };
    DrawRectangleRounded(outline, 0.28f, 8, OUTLINE_DARK);
    DrawRectangleRounded(drawRec, 0.28f, 8, fill);

    // Top Glossy Shine Strip
    Rectangle shine = { drawRec.x + 12, drawRec.y + 5, drawRec.width - 24, drawRec.height * 0.26f };
    DrawRectangleRounded(shine, 0.5f, 6, { 255, 255, 255, 65 });

    Vector2 sz = MeasureTextEx(gameFont, text, fontSize, FONT_SPACING);
    float tx = drawRec.x + (drawRec.width - sz.x) / 2.0f;
    float ty = drawRec.y + (drawRec.height - sz.y) / 2.0f;
    DrawOutlinedText(text, tx, ty, fontSize, TXT_WHITE, OUTLINE_DARK);

    return hover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void DrawCuteStar(float cx, float cy, float r, Color col) {
    Vector2 pts[10];
    for (int i = 0; i < 10; i++) {
        float angle = -PI / 2.0f + i * (PI / 5.0f);
        float rad = (i % 2 == 0) ? r : r * 0.45f;
        pts[i] = { cx + cosf(angle) * rad, cy + sinf(angle) * rad };
    }
    for (int i = 0; i < 10; i++) {
        DrawTriangle({ cx, cy }, pts[(i + 1) % 10], pts[i], col);
    }
}

void DrawBackground() {
    ClearBackground(MINT_LIGHT);

    int W = GetScreenWidth();
    int H = GetScreenHeight();

    // Wavy outer green bands on left & right sides
    for (int y = 0; y <= H; y += 12) {
        float waveL = 135.0f + sinf(y * 0.014f) * 55.0f;
        float waveR = 135.0f + cosf(y * 0.014f + 1.0f) * 55.0f;
        DrawRectangle(0, y, (int)waveL, 14, MINT_WAVE);
        DrawRectangle(W - (int)waveR, y, (int)waveR, 14, MINT_WAVE);
    }

    // Scattered white stars
    DrawCuteStar(72,  85,  13, TXT_WHITE);
    DrawCuteStar(935, 95,  14, TXT_WHITE);
    DrawCuteStar(55,  360, 11, TXT_WHITE);
    DrawCuteStar(945, 390, 12, TXT_WHITE);
    DrawCuteStar(82,  625, 14, TXT_WHITE);
    DrawCuteStar(920, 615, 13, TXT_WHITE);
}

// ===================== EXPRESSIVE CARTOON HANGMAN =====================
void DrawHangman(int x, int y, int wrong, bool happy = false) {
    float t = (float)GetTime();

    Color woodMain = SUN_ORANGE;
    Color woodDark = ORANGE_DARK;
    Color ropeCol  = { 210, 165, 95, 255 };

    // Ground Shadow
    DrawEllipse(x + 150, y + 258, 115, 12, { 155, 200, 120, 200 });

    // Sunny Orange-Gold Wooden Gallows
    DrawRectangleRounded({ (float)x + 22, (float)y + 245, 220, 14 }, 0.5f, 6, woodDark);
    DrawRectangleRounded({ (float)x + 22, (float)y + 242, 220, 11 }, 0.5f, 6, woodMain);
    DrawRectangleRounded({ (float)x + 56, (float)y + 20,  14, 226 }, 0.4f, 6, woodMain);
    DrawRectangleRounded({ (float)x + 50, (float)y + 20,  148, 13 }, 0.4f, 6, woodMain);
    DrawLineEx({ (float)x + 66, (float)y + 72 }, { (float)x + 112, (float)y + 26 }, 8, woodDark);

    // Bolts
    DrawCircle(x + 63, y + 27, 3, OUTLINE_DARK);
    DrawCircle(x + 63, y + 248, 3, OUTLINE_DARK);
    DrawCircle(x + 180, y + 27, 3, OUTLINE_DARK);

    // Happy Celebrating Character (Main Menu & Victory)
    if (happy) {
        float bounce = fabsf(sinf(t * 4.5f)) * 12.0f;
        float cx = x + 175.0f;
        float cy = y + 118.0f - bounce;

        DrawLineEx({ (float)x + 180, (float)y + 32 }, { (float)x + 180, (float)y + 62 }, 4, ropeCol);

        // Sparkles
        DrawCuteStar(cx - 48, cy - 18 + sinf(t * 5) * 4, 7, SUN_ORANGE);
        DrawCuteStar(cx + 50, cy - 22 + cosf(t * 5) * 4, 8, LEAF_GREEN);

        // Legs + Orange Sneakers
        DrawLineEx({ cx - 10, cy + 72 }, { cx - 22, cy + 118 }, 7, OUTLINE_DARK);
        DrawLineEx({ cx + 10, cy + 72 }, { cx + 22, cy + 118 }, 7, OUTLINE_DARK);
        DrawEllipse((int)(cx - 26), (int)(cy + 120), 11, 6, SUN_ORANGE);
        DrawEllipse((int)(cx + 26), (int)(cy + 120), 11, 6, SUN_ORANGE);

        // Raised Celebrating Arms
        DrawLineEx({ cx - 16, cy + 36 }, { cx - 44, cy + 4  }, 7, SKIN_COL);
        DrawLineEx({ cx + 16, cy + 36 }, { cx + 44, cy + 4  }, 7, SKIN_COL);
        DrawCircle((int)(cx - 45), (int)(cy + 2), 6, SKIN_COL);
        DrawCircle((int)(cx + 45), (int)(cy + 2), 6, SKIN_COL);

        // Leaf Green Hoodie with Orange Stripe
        DrawRectangleRounded({ cx - 19, cy + 24, 38, 54 }, 0.45f, 8, LEAF_GREEN);
        DrawRectangle((int)(cx - 19), (int)(cy + 46), 38, 9, SUN_ORANGE);

        // Head + Sunny Orange Spiky Hair
        DrawCircle((int)cx, (int)cy, 25, SKIN_COL);
        DrawCircleLines((int)cx, (int)cy, 25, OUTLINE_DARK);
        DrawTriangle({ cx - 14, cy - 20 }, { cx - 4, cy - 36 }, { cx + 4, cy - 22 }, SUN_ORANGE);
        DrawTriangle({ cx - 2, cy - 22 }, { cx + 10, cy - 38 }, { cx + 16, cy - 19 }, SUN_ORANGE);

        // Happy Face
        DrawCircle((int)(cx - 9), (int)(cy - 4), 4, OUTLINE_DARK);
        DrawCircle((int)(cx + 9), (int)(cy - 4), 4, OUTLINE_DARK);
        DrawCircle((int)(cx - 8), (int)(cy - 5), 1.5f, TXT_WHITE);
        DrawCircle((int)(cx + 10), (int)(cy - 5), 1.5f, TXT_WHITE);
        DrawCircleSector({ cx, cy + 6 }, 11, 0, 180, 12, OUTLINE_DARK);
        DrawCircleSector({ cx, cy + 9 }, 6, 0, 180, 10, TONGUE_PINK);
        return;
    }

    // Gentle pendulum sway
    float sway = (wrong > 0) ? sinf(t * 2.4f) * (3.0f + wrong * 0.8f) : 0.0f;
    float hx = x + 180.0f + sway;
    float hy = y + 84.0f;

    // Rope + Knot
    DrawLineEx({ (float)x + 180, (float)y + 32 }, { hx, hy - 22 }, 4, ropeCol);
    DrawRectangleRounded({ hx - 6, hy - 28, 12, 8 }, 0.4f, 4, ropeCol);

    // 5. Right Leg
    if (wrong >= 5) {
        DrawLineEx({ hx + 8, hy + 72 }, { hx + 24 + sway * 0.4f, hy + 118 }, 7, OUTLINE_DARK);
        DrawEllipse((int)(hx + 27 + sway * 0.4f), (int)(hy + 120), 10, 6, SUN_ORANGE);
    }
    // 6. Left Leg
    if (wrong >= 6) {
        DrawLineEx({ hx - 8, hy + 72 }, { hx - 24 + sway * 0.4f, hy + 118 }, 7, OUTLINE_DARK);
        DrawEllipse((int)(hx - 27 + sway * 0.4f), (int)(hy + 120), 10, 6, SUN_ORANGE);
    }

    // 3. Right Arm
    if (wrong >= 3) {
        float armY = (wrong >= 6) ? hy + 68 : hy + 56;
        DrawLineEx({ hx + 16, hy + 34 }, { hx + 40 + sway * 0.3f, armY }, 6, SKIN_COL);
        DrawCircle((int)(hx + 41 + sway * 0.3f), (int)armY, 5, SKIN_COL);
    }
    // 4. Left Arm
    if (wrong >= 4) {
        float armY = (wrong >= 6) ? hy + 68 : hy + 56;
        DrawLineEx({ hx - 16, hy + 34 }, { hx - 40 + sway * 0.3f, armY }, 6, SKIN_COL);
        DrawCircle((int)(hx - 41 + sway * 0.3f), (int)armY, 5, SKIN_COL);
    }

    // 2. Hoodie Body
    if (wrong >= 2) {
        Color shirtCol = (wrong >= 5) ? CORAL_RED : LEAF_GREEN;
        DrawRectangleRounded({ hx - 18, hy + 23, 36, 52 }, 0.45f, 8, shirtCol);
        DrawRectangle((int)(hx - 18), (int)(hy + 44), 36, 8, SUN_ORANGE);
        DrawCircle((int)hx, (int)(hy + 33), 3, SUN_ORANGE);
    }

    // 1. Expressive Cartoon Head
    if (wrong >= 1) {
        DrawTriangle({ hx - 14, hy - 18 }, { hx - 5, hy - 33 }, { hx + 4, hy - 20 }, SUN_ORANGE);
        DrawTriangle({ hx - 1, hy - 20 }, { hx + 10, hy - 35 }, { hx + 16, hy - 18 }, SUN_ORANGE);

        DrawCircle((int)hx, (int)hy, 24, SKIN_COL);
        DrawCircleLines((int)hx, (int)hy, 24, (wrong >= 5) ? CORAL_RED : OUTLINE_DARK);

        // Rosy cheeks
        DrawCircle((int)(hx - 14), (int)(hy + 5), 4, { 255, 130, 150, 150 });
        DrawCircle((int)(hx + 14), (int)(hy + 5), 4, { 255, 130, 150, 150 });

        if (wrong == 1) {
            DrawCircle((int)(hx - 8), (int)(hy - 4), 4, OUTLINE_DARK);
            DrawCircle((int)(hx + 8), (int)(hy - 4), 4, OUTLINE_DARK);
            DrawCircle((int)hx, (int)(hy + 9), 4, OUTLINE_DARK);
            DrawCircle((int)(hx + 19), (int)(hy - 12), 4, SWEAT_BLUE);
        }
        else if (wrong == 2 || wrong == 3) {
            DrawLineEx({ hx - 13, hy - 10 }, { hx - 4, hy - 13 }, 2.5f, OUTLINE_DARK);
            DrawLineEx({ hx + 4,  hy - 13 }, { hx + 13, hy - 10 }, 2.5f, OUTLINE_DARK);
            DrawCircle((int)(hx - 8), (int)(hy - 4), 4, OUTLINE_DARK);
            DrawCircle((int)(hx + 8), (int)(hy - 4), 4, OUTLINE_DARK);
            DrawLineEx({ hx - 8, hy + 11 }, { hx, hy + 7 }, 3, OUTLINE_DARK);
            DrawLineEx({ hx, hy + 7 }, { hx + 8, hy + 11 }, 3, OUTLINE_DARK);
            DrawCircle((int)(hx + 19), (int)(hy - 10), 4, SWEAT_BLUE);
        }
        else if (wrong == 4 || wrong == 5) {
            DrawCircle((int)(hx - 8), (int)(hy - 4), 6, TXT_WHITE);
            DrawCircle((int)(hx + 8), (int)(hy - 4), 6, TXT_WHITE);
            DrawCircle((int)(hx - 8), (int)(hy - 4), 2.5f, OUTLINE_DARK);
            DrawCircle((int)(hx + 8), (int)(hy - 4), 2.5f, OUTLINE_DARK);
            DrawEllipse((int)hx, (int)(hy + 10), 7, 8, OUTLINE_DARK);
            DrawCircle((int)(hx + 21), (int)(hy - 12), 4.5f, SWEAT_BLUE);
            DrawCircle((int)(hx - 21), (int)(hy - 8), 3.5f, SWEAT_BLUE);
        }
        else {
            // Dizzy X X eyes + Tongue out + Spinning Stars
            DrawLineEx({ hx - 13, hy - 9 }, { hx - 4, hy }, 3, CORAL_RED);
            DrawLineEx({ hx - 4,  hy - 9 }, { hx - 13, hy }, 3, CORAL_RED);
            DrawLineEx({ hx + 4,  hy - 9 }, { hx + 13, hy }, 3, CORAL_RED);
            DrawLineEx({ hx + 13, hy - 9 }, { hx + 4, hy }, 3, CORAL_RED);

            DrawLineEx({ hx - 10, hy + 9 }, { hx + 10, hy + 9 }, 3, OUTLINE_DARK);
            DrawEllipse((int)(hx + 4), (int)(hy + 14), 5, 7, TONGUE_PINK);

            float sx1 = hx + cosf(t * 4.0f) * 24.0f;
            float sy1 = hy - 34.0f + sinf(t * 4.0f) * 6.0f;
            float sx2 = hx + cosf(t * 4.0f + 3.14f) * 24.0f;
            float sy2 = hy - 34.0f + sinf(t * 4.0f + 3.14f) * 6.0f;
            DrawCuteStar(sx1, sy1, 6, SUN_ORANGE);
            DrawCuteStar(sx2, sy2, 6, LEAF_GREEN);
        }
    }
}

// ===================== FILE & STATS LOGIC =====================

void saveGame() {
    ofstream write("saveFile.txt");
    if (!write) return;
    write << played << endl;
    write << win << endl;
    write << bestStreak << endl;
    for (int i = 0; i < 5; i++) {
        write << topScores[i] << endl;
    }
}

void loadStats() {
    ifstream read("saveFile.txt");
    if (!read) return;
    read >> played >> win >> bestStreak;
    for (int i = 0; i < 5; i++) {
        if (!(read >> topScores[i])) topScores[i] = 0;
    }
}

void addScoreToBoard(int newScore) {
    if (newScore > topScores[4]) {
        topScores[4] = newScore;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                if (topScores[j] < topScores[j + 1]) {
                    swap(topScores[j], topScores[j + 1]);
                }
            }
        }
    }
}

string getCategoryName(int c) {
    if (c == 1) return "Food";
    if (c == 2) return "Animals";
    if (c == 3) return "Transportation";
    if (c == 4) return "Colors";
    return "Plants";
}

void read_catagory(int c) {
    selectedCategory = c;
    categoryName = getCategoryName(c);
    word_count = 0;

    ifstream read;
    if (c == 1) read.open("catagory_food.txt");
    else if (c == 2) read.open("catagory_animal.txt");
    else if (c == 3) read.open("catagory_tran.txt");
    else if (c == 4) read.open("catagory_color.txt");
    else read.open("catagory_plants.txt");

    if (read) {
        string word;
        while (getline(read, word) && word_count < 100) {
            if (!word.empty() && word.back() == '\r') word.pop_back();
            if (word.empty()) continue;

            bool isWord = true;
            for (int i = 0; i < (int)word.length(); i++) {
                char ch = word[i];
                if (!isalpha((unsigned char)ch)) {
                    isWord = false;
                    break;
                }
                word[i] = (char)toupper((unsigned char)ch);
            }
            if (isWord) {
                read_arr[word_count++] = word;
            }
        }
        read.close();
    }

    if (word_count == 0) {
        const char* backup[5][8] = {
            { "PIZZA", "BURGER", "BIRYANI", "PASTA", "MANGO", "NOODLES", "SAMOSA", "DONUT" },
            { "TIGER", "ELEPHANT", "DOLPHIN", "PENGUIN", "GIRAFFE", "FALCON", "PANDA", "ZEBRA" },
            { "AIRPLANE", "SUBWAY", "BICYCLE", "SCOOTER", "HELICOPTER", "TRAIN", "ROCKET", "YACHT" },
            { "PURPLE", "YELLOW", "CRIMSON", "EMERALD", "VIOLET", "ORANGE", "INDIGO", "SILVER" },
            { "CACTUS", "SUNFLOWER", "BAMBOO", "ORCHID", "LAVENDER", "JASMINE", "BANYAN", "LOTUS" }
        };
        int idx = (c >= 1 && c <= 5) ? c - 1 : 0;
        for (int i = 0; i < 8; i++) {
            read_arr[word_count++] = backup[idx][i];
        }
    }
}

// ===================== CORE HANGMAN GAMEPLAY LOGIC =====================

string cleanWord(string raw) {
    string res = "";
    for (int i = 0; i < (int)raw.length(); i++) {
        if (isalpha((unsigned char)raw[i])) {
            res += (char)toupper((unsigned char)raw[i]);
        }
    }
    return res;
}

void startRound(string rawWord) {
    secretWord = cleanWord(rawWord);
    shownWord = string(secretWord.length(), '_');
    for (int i = 0; i < 26; i++) usedLetters[i] = false;
    wrongLettersStr = "";
    wrongCount = 0;
    gameOver = false;
    playerWon = false;
    lastScoreEarned = 0;
    inputText = "";
    feedbackMsg = (guessMode == 1) ? "Click a letter or type A-Z!" : "Type the full word & press ENTER!";
    feedbackColor = LEAF_GREEN;
    currentScreen = SCR_PLAY;
}

void finishRound(bool won) {
    gameOver = true;
    playerWon = won;
    played++;
    if (won) {
        win++;
        streak++;
        if (streak > bestStreak) bestStreak = streak;
        lastScoreEarned = (10 * (int)secretWord.length()) + (20 * (6 - wrongCount));
        addScoreToBoard(lastScoreEarned);
        feedbackMsg = "YOU WON!!";
        feedbackColor = LEAF_GREEN;
    } else {
        streak = 0;
        feedbackMsg = "YOU LOSE!! Word was: " + secretWord;
        feedbackColor = CORAL_RED;
    }
    saveGame();
}

bool hintGame() {
    int n = (int)secretWord.length();
    int blanks[64];
    int a = 0;
    for (int i = 0; i < n && a < 64; i++) {
        if (shownWord[i] == '_') {
            blanks[a++] = i;
        }
    }
    if (a <= 1) return false;
    int pick = blanks[rand() % a];
    shownWord[pick] = secretWord[pick];
    return true;
}

void useHint() {
    if (gameOver) return;
    if (wrongCount >= 5) {
        feedbackMsg = "No hint after 5 wrong guesses!";
        feedbackColor = CORAL_RED;
        return;
    }
    if (hintGame()) {
        wrongCount++;
        feedbackMsg = "Hint revealed a letter! (+1 Wrong)";
        feedbackColor = SUN_ORANGE;
    } else {
        feedbackMsg = "No hint with only 1 letter left!";
        feedbackColor = CORAL_RED;
    }
}

void guessLetter(char ch) {
    if (gameOver) return;
    ch = (char)toupper((unsigned char)ch);
    int idx = ch - 'A';
    if (idx < 0 || idx >= 26) return;

    if (usedLetters[idx]) {
        feedbackMsg = "Repeated letter!";
        feedbackColor = SUN_ORANGE;
        return;
    }
    usedLetters[idx] = true;

    bool hit = false;
    for (int i = 0; i < (int)secretWord.length(); i++) {
        if (secretWord[i] == ch) {
            shownWord[i] = ch;
            hit = true;
        }
    }

    if (hit) {
        feedbackMsg = "Correct Guess!!";
        feedbackColor = LEAF_GREEN;
    } else {
        wrongCount++;
        wrongLettersStr += ch;
        wrongLettersStr += ' ';
        feedbackMsg = "Wrong Guess!!";
        feedbackColor = CORAL_RED;
    }

    if (shownWord == secretWord) finishRound(true);
    else if (wrongCount >= 6) finishRound(false);
}

void guessWholeWord(string attempt) {
    if (gameOver) return;
    attempt = cleanWord(attempt);
    if (attempt.empty()) return;

    if (attempt == secretWord) {
        shownWord = secretWord;
        finishRound(true);
    } else {
        wrongCount += 2;
        if (wrongCount > 6) wrongCount = 6;
        feedbackMsg = "Incorrect word! (+2 Wrong)";
        feedbackColor = CORAL_RED;
        if (wrongCount >= 6) finishRound(false);
    }
}

// ===================== COMPUTER GUESSER LOGIC =====================

void startComputerGuesser(string rawWord) {
    secretWord = cleanWord(rawWord);
    int n = (int)secretWord.length();
    shownWord = string(n, '_');
    wrongCount = 0;
    wrongLettersStr = "";
    for (int i = 0; i < 26; i++) compGuessed[i] = false;

    compCandCount = 0;
    for (int i = 0; i < word_count; i++) {
        if ((int)read_arr[i].length() == n) {
            compCand[compCandCount++] = read_arr[i];
        }
    }

    compTimer = 0.0f;
    compDone = false;
    compStatus = "Computer is analyzing possible words...";
    currentScreen = SCR_COMP_PLAY;
}

void stepComputerGuesser() {
    if (compDone) return;
    int n = (int)secretWord.length();

    if (compCandCount == 0) {
        compStatus = "Your word is not in my list!";
        compDone = true;
        return;
    }

    int freq[26] = {};
    for (int i = 0; i < compCandCount; i++) {
        bool seen[26] = {};
        for (int j = 0; j < n; j++) {
            int k = compCand[i][j] - 'A';
            if (k >= 0 && k < 26 && !seen[k]) {
                seen[k] = true;
                freq[k]++;
            }
        }
    }

    int best = -1;
    for (int k = 0; k < 26; k++) {
        if (!compGuessed[k] && freq[k] > 0 && (best == -1 || freq[k] > freq[best])) {
            best = k;
        }
    }

    if (best == -1) {
        compStatus = "Computer ran out of guesses!";
        compDone = true;
        return;
    }

    char ch = (char)('A' + best);
    compGuessed[best] = true;

    bool hit = false;
    for (int i = 0; i < n; i++) {
        if (secretWord[i] == ch) {
            shownWord[i] = ch;
            hit = true;
        }
    }

    if (hit) {
        compStatus = string("Computer guessed '") + ch + "' -> CORRECT!";
    } else {
        wrongCount++;
        wrongLettersStr += ch;
        wrongLettersStr += ' ';
        compStatus = string("Computer guessed '") + ch + "' -> WRONG!";
    }

    int keep = 0;
    for (int i = 0; i < compCandCount; i++) {
        bool ok = true;
        for (int j = 0; j < n; j++) {
            if (shownWord[j] != '_') {
                if (compCand[i][j] != shownWord[j]) ok = false;
            } else if (compGuessed[compCand[i][j] - 'A']) {
                ok = false;
            }
        }
        if (ok) compCand[keep++] = compCand[i];
    }
    compCandCount = keep;

    if (shownWord == secretWord) {
        compStatus = "COMPUTER WON!! Word: " + secretWord;
        compDone = true;
    } else if (wrongCount >= 6) {
        compStatus = "COMPUTER LOST!! Word was: " + secretWord;
        compDone = true;
    }
}

void handleTextTyping(int maxLen) {
    int key = GetCharPressed();
    while (key > 0) {
        if (isalpha(key) && (int)inputText.length() < maxLen) {
            inputText += (char)toupper(key);
            inputError = "";
        }
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !inputText.empty()) {
        inputText.pop_back();
    }
}

// ===================== MAIN PROGRAM =====================

int main() {
    srand((unsigned int)time(0));
    loadStats();

    const int W = 1000;
    const int H = 700;
    InitWindow(W, H, "HANGMAN - Fresh Mint & Sunny Orange Edition");
    SetTargetFPS(60);
    LoadPatrickHandFont();

    while (!WindowShouldClose() && !shouldExit) {
        if (currentScreen == SCR_COMP_PLAY && !compDone) {
            compTimer += GetFrameTime();
            if (compTimer >= 0.85f) {
                compTimer = 0.0f;
                stepComputerGuesser();
            }
        }

        BeginDrawing();
        DrawBackground();

        // ==================== 1. MAIN MENU ====================
        if (currentScreen == SCR_MENU) {
            DrawCenteredOutlined("HANGMAN", W / 2, 20, 74, SUN_ORANGE);
            DrawLineEx({ W / 2.0f - 165.0f, 96.0f }, { W / 2.0f + 165.0f, 96.0f }, 3.0f, LEAF_GREEN);
            DrawCenteredClean("Fresh Mint & Sunny Edition", W / 2, 105, 24, TXT_DARK);

            // Left Preview Card with Happy Bouncing Character
            DrawCard({ 60, 155, 340, 445 }, CARD_CREAM, LEAF_GREEN);
            DrawHangman(92, 195, 0, true);
            DrawCenteredOutlined("Ready to Play?", 230, 505, 28, LEAF_GREEN);
            DrawCenteredClean(TextFormat("Wins: %d  |  Best Streak: %d", win, bestStreak), 230, 546, 22, TXT_MUTED);

            // Right Menu Buttons
            float bx = 445, bw = 490, bh = 62;
            if (GuiButton({ bx, 155, bw, bh }, "1. Play Random Category", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 24)) {
                playSource = 1;
                int rCat = (rand() % 5) + 1;
                read_catagory(rCat);
                secretWord = read_arr[rand() % word_count];
                currentScreen = SCR_MODE_SELECT;
            }
            if (GuiButton({ bx, 232, bw, bh }, "2. Choose a Category", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 24)) {
                playSource = 2;
                fromComputerMode = false;
                currentScreen = SCR_CATEGORY;
            }
            if (GuiButton({ bx, 309, bw, bh }, "3. Play With Your Friend", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 24)) {
                playSource = 3;
                secretForComputer = false;
                inputText = "";
                inputError = "";
                currentScreen = SCR_SECRET_INPUT;
            }
            if (GuiButton({ bx, 386, bw, bh }, "4. Show Stats & Scoreboard", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 24)) {
                loadStats();
                currentScreen = SCR_STATS;
            }
            if (GuiButton({ bx, 463, bw, bh }, "5. Computer Guesser", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 24)) {
                fromComputerMode = true;
                currentScreen = SCR_CATEGORY;
            }
            if (GuiButton({ bx, 540, bw, 58 }, "Exit Game", CORAL_RED, { 252, 96, 96, 255 }, RED_DARK, 23)) {
                currentScreen = SCR_QUIT_CONFIRM;
            }
        }

        // ==================== 2. CATEGORY SELECT ====================
        else if (currentScreen == SCR_CATEGORY) {
            DrawCenteredOutlined(fromComputerMode ? "Computer Guesser - Category" : "Choose a Category", W / 2, 44, 42, LEAF_GREEN);
            DrawLineEx({ W / 2.0f - 190.0f, 92.0f }, { W / 2.0f + 190.0f, 92.0f }, 2.5f, SUN_ORANGE);
            DrawCenteredClean("Pick a word pack to begin!", W / 2, 102, 24, TXT_DARK);

            const char* cats[5] = { "1. Food", "2. Animals", "3. Transportation", "4. Colors", "5. Plants" };
            for (int i = 0; i < 5; i++) {
                Rectangle btn = { 260, 165.0f + i * 78.0f, 480, 62 };
                if (GuiButton(btn, cats[i], LEAF_GREEN, SUN_ORANGE, LEAF_DARK, 27)) {
                    read_catagory(i + 1);
                    if (fromComputerMode) {
                        currentScreen = SCR_COMP_PICK;
                    } else {
                        secretWord = read_arr[rand() % word_count];
                        currentScreen = SCR_MODE_SELECT;
                    }
                }
            }

            if (GuiButton({ 40, 40, 130, 46 }, "< Back", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                currentScreen = SCR_MENU;
            }
        }

        // ==================== 3. GUESS MODE SELECT ====================
        else if (currentScreen == SCR_MODE_SELECT) {
            DrawCard({ 170, 140, 660, 400 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredOutlined("Select Guessing Mode", W / 2, 178, 40, LEAF_GREEN);
            DrawLineEx({ W / 2.0f - 180.0f, 224.0f }, { W / 2.0f + 180.0f, 224.0f }, 2.5f, SUN_ORANGE);

            if (playSource == 1)
                DrawCenteredClean(TextFormat("Random Category: %s", categoryName.c_str()), W / 2, 238, 26, SUN_ORANGE);
            else if (playSource == 2)
                DrawCenteredClean(TextFormat("Category: %s", categoryName.c_str()), W / 2, 238, 26, TXT_DARK);
            else
                DrawCenteredClean("Friend's Secret Word Ready!", W / 2, 238, 26, LEAF_GREEN);

            if (GuiButton({ 230, 295, 540, 75 }, "1. Guess Letter by Letter (With Hints)", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                guessMode = 1;
                startRound(secretWord);
            }
            if (GuiButton({ 230, 395, 540, 75 }, "2. Guess Whole Word (-2 on Wrong)", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 23)) {
                guessMode = 2;
                startRound(secretWord);
            }

            if (GuiButton({ 40, 40, 130, 46 }, "< Menu", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                currentScreen = SCR_MENU;
            }
        }

        // ==================== 4. SECRET WORD INPUT ====================
        else if (currentScreen == SCR_SECRET_INPUT) {
            handleTextTyping(18);

            DrawCard({ 160, 145, 680, 390 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredOutlined(secretForComputer ? "Enter Word for Computer" : "Enter Secret Word", W / 2, 178, 38, LEAF_GREEN);
            DrawCenteredClean("Hide screen from your friend! (Letters A-Z only)", W / 2, 230, 23, TXT_MUTED);

            DrawCard({ 230, 285, 540, 70 }, TILE_MINT, LEAF_GREEN);
            string masked(inputText.length(), '*');
            if (masked.empty())
                DrawCenteredClean("Type here...", W / 2, 305, 28, TXT_MUTED);
            else
                DrawCenteredOutlined(masked.c_str(), W / 2, 300, 38, SUN_ORANGE);

            if (!inputError.empty()) {
                DrawCenteredClean(inputError.c_str(), W / 2, 370, 23, CORAL_RED);
            }

            bool enterPressed = IsKeyPressed(KEY_ENTER);
            if (GuiButton({ 340, 415, 320, 65 }, "Start Game", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 27) || enterPressed) {
                if (inputText.empty()) {
                    inputError = "Word must contain at least one letter!";
                } else if (secretForComputer) {
                    startComputerGuesser(inputText);
                } else {
                    secretWord = inputText;
                    currentScreen = SCR_MODE_SELECT;
                }
            }

            if (GuiButton({ 40, 40, 130, 46 }, "< Menu", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                currentScreen = SCR_MENU;
            }
        }

        // ==================== 5. COMPUTER WORD PICK ====================
        else if (currentScreen == SCR_COMP_PICK) {
            DrawCard({ 170, 150, 660, 370 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredOutlined("Computer Guesser", W / 2, 185, 40, LEAF_GREEN);
            DrawCenteredClean(TextFormat("Category: %s", categoryName.c_str()), W / 2, 238, 26, TXT_MUTED);

            if (GuiButton({ 230, 295, 540, 72 }, "1. Program Picks a Random Word", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 24)) {
                startComputerGuesser(read_arr[rand() % word_count]);
            }
            if (GuiButton({ 230, 390, 540, 72 }, "2. I Type My Own Word", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 24)) {
                secretForComputer = true;
                inputText = "";
                inputError = "";
                currentScreen = SCR_SECRET_INPUT;
            }

            if (GuiButton({ 40, 40, 130, 46 }, "< Back", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                currentScreen = SCR_CATEGORY;
            }
        }

        // ==================== 6. MAIN GAMEPLAY SCREEN ====================
        else if (currentScreen == SCR_PLAY) {
            if (!gameOver) {
                if (guessMode == 1) {
                    int key = GetCharPressed();
                    while (key > 0) {
                        if (isalpha(key)) guessLetter((char)key);
                        else if (key == '?') useHint();
                        key = GetCharPressed();
                    }
                } else {
                    handleTextTyping(20);
                    if (IsKeyPressed(KEY_ENTER) && !inputText.empty()) {
                        guessWholeWord(inputText);
                        inputText = "";
                    }
                }
            }

            if (GuiButton({ 30, 22, 125, 44 }, "< Menu", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 22)) {
                currentScreen = SCR_MENU;
            }

            string topTitle = (playSource == 3) ? "Friend Mode" : ("Category: " + categoryName);
            DrawCenteredOutlined(topTitle.c_str(), W / 2, 24, 34, LEAF_GREEN);

            DrawCard({ 765, 22, 205, 44 }, CARD_CREAM, (wrongCount >= 5) ? CORAL_RED : LEAF_GREEN);
            DrawCenteredClean(TextFormat("Wrong: %d / 6", wrongCount), 867, 30, 24, (wrongCount >= 5) ? CORAL_RED : TXT_DARK);

            // LEFT PANEL: Expressive Hangman + Lives Dots
            DrawCard({ 30, 90, 350, 385 }, CARD_CREAM, LEAF_GREEN);
            DrawHangman(70, 108, wrongCount, gameOver && playerWon);

            for (int i = 0; i < 6; i++) {
                Color dotCol = (i < (6 - wrongCount)) ? LEAF_GREEN : CORAL_RED;
                DrawCircle(130 + i * 30, 425, 9, dotCol);
                DrawCircleLines(130 + i * 30, 425, 9, OUTLINE_DARK);
            }
            DrawCenteredClean("Lives Remaining", 205, 444, 20, TXT_MUTED);

            // RIGHT PANEL: Word Tiles, Feedback, Hint / Whole Word Box
            DrawCard({ 405, 90, 565, 385 }, CARD_CREAM, LEAF_GREEN);

            int n = (int)secretWord.length();
            int tileW = (n > 10) ? 38 : 48;
            int gap = 8;
            int totalW = n * tileW + (n - 1) * gap;
            int startX = 405 + (565 - totalW) / 2;

            for (int i = 0; i < n; i++) {
                Rectangle tile = { (float)(startX + i * (tileW + gap)), 135, (float)tileW, 60 };
                Color border = (shownWord[i] != '_') ? SUN_ORANGE : LEAF_GREEN;
                DrawCard(tile, TILE_MINT, border, 0.22f);
                if (shownWord[i] != '_') {
                    char letter[2] = { shownWord[i], '\0' };
                    DrawCenteredClean(letter, tile.x + tileW / 2.0f, 144, 38, TXT_DARK);
                } else {
                    DrawLineEx({ tile.x + 10, tile.y + 46 }, { tile.x + tileW - 10, tile.y + 46 }, 3.0f, LEAF_GREEN);
                }
            }

            DrawCenteredClean(feedbackMsg.c_str(), 687, 222, 26, feedbackColor);

            string wrongDisp = "Wrong Letters: " + (wrongLettersStr.empty() ? "None" : wrongLettersStr);
            DrawCenteredClean(wrongDisp.c_str(), 687, 264, 23, TXT_MUTED);

            if (!gameOver) {
                if (guessMode == 1) {
                    if (GuiButton({ 510, 326, 355, 58 }, "Get Hint (?)  [+1 Wrong]", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 23)) {
                        useHint();
                    }
                    DrawCenteredClean("Tip: Press '?' on keyboard for quick hint", 687, 404, 20, TXT_MUTED);
                } else {
                    DrawCard({ 460, 315, 320, 56 }, TILE_MINT, LEAF_GREEN);
                    if (inputText.empty())
                        DrawCleanText("Type word...", 478, 328, 26, TXT_MUTED);
                    else
                        DrawCleanText(inputText.c_str(), 478, 328, 26, TXT_DARK);

                    if (GuiButton({ 795, 315, 140, 56 }, "Guess", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 25)) {
                        if (!inputText.empty()) {
                            guessWholeWord(inputText);
                            inputText = "";
                        }
                    }
                    DrawCenteredClean("Incorrect word adds +2 wrong!", 687, 395, 21, TXT_MUTED);
                }
            } else {
                if (playerWon) {
                    DrawCenteredClean(TextFormat("Score Earned: +%d  |  Streak: %d", lastScoreEarned, streak), 687, 325, 26, SUN_ORANGE);
                } else {
                    DrawCenteredClean("Better luck next time!", 687, 325, 26, TXT_MUTED);
                }
            }

            // BOTTOM PANEL: Interactive A-Z Keyboard OR Game Over Actions
            DrawCard({ 30, 495, 940, 175 }, CARD_CREAM, gameOver ? (playerWon ? LEAF_GREEN : CORAL_RED) : LEAF_GREEN);

            if (!gameOver && guessMode == 1) {
                int keyW = 62, keyH = 58, keyGap = 8;
                int startKX = 30 + (940 - (13 * keyW + 12 * keyGap)) / 2;

                for (int i = 0; i < 26; i++) {
                    int row = i / 13;
                    int col = i % 13;
                    Rectangle kRec = {
                        (float)(startKX + col * (keyW + keyGap)),
                        (float)(516 + row * (keyH + 14)),
                        (float)keyW,
                        (float)keyH
                    };
                    char ch = (char)('A' + i);
                    char label[2] = { ch, '\0' };

                    if (usedLetters[i]) {
                        bool inWord = (secretWord.find(ch) != string::npos);
                        Color usedCol = inWord ? LEAF_GREEN : CORAL_RED;
                        DrawCard(kRec, usedCol, OUTLINE_DARK, 0.25f);
                        DrawCenteredOutlined(label, kRec.x + keyW / 2.0f, kRec.y + 12, 30, TXT_WHITE);
                    } else {
                        if (GuiButton(kRec, label, LEAF_GREEN, SUN_ORANGE, LEAF_DARK, 30)) {
                            guessLetter(ch);
                        }
                    }
                }
            } else if (!gameOver && guessMode == 2) {
                DrawCenteredOutlined("Whole Word Challenge Mode", W / 2, 540, 32, LEAF_GREEN);
                DrawCenteredClean("Use your keyboard to type the full word above, then press ENTER.", W / 2, 588, 23, TXT_DARK);
            } else {
                DrawCenteredOutlined(playerWon ? "Victory! You Saved the Hangman!" : "Game Over!", W / 2, 515, 32, playerWon ? LEAF_GREEN : CORAL_RED);

                if (GuiButton({ 230, 575, 250, 62 }, "Play Again", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 25)) {
                    if (playSource == 1) {
                        read_catagory((rand() % 5) + 1);
                        startRound(read_arr[rand() % word_count]);
                    } else if (playSource == 2) {
                        startRound(read_arr[rand() % word_count]);
                    } else {
                        secretForComputer = false;
                        inputText = "";
                        inputError = "";
                        currentScreen = SCR_SECRET_INPUT;
                    }
                }
                if (GuiButton({ 520, 575, 250, 62 }, "Main Menu", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 25)) {
                    currentScreen = SCR_MENU;
                }
            }
        }

        // ==================== 7. COMPUTER GUESSER PLAY ====================
        else if (currentScreen == SCR_COMP_PLAY) {
            if (GuiButton({ 30, 22, 125, 44 }, "< Menu", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 22)) {
                currentScreen = SCR_MENU;
            }
            DrawCenteredOutlined("Computer Guesser (Live AI)", W / 2, 24, 34, LEAF_GREEN);

            DrawCard({ 30, 95, 350, 420 }, CARD_CREAM, LEAF_GREEN);
            DrawHangman(70, 125, wrongCount, compDone && shownWord == secretWord);
            DrawCenteredClean(TextFormat("Wrong: %d / 6", wrongCount), 205, 455, 26, (wrongCount >= 5) ? CORAL_RED : TXT_DARK);

            DrawCard({ 405, 95, 565, 420 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredClean(TextFormat("Category: %s", categoryName.c_str()), 687, 122, 24, TXT_MUTED);
            DrawCenteredClean(TextFormat("Words Still Possible: %d", compCandCount), 687, 158, 27, SUN_ORANGE);

            int n = (int)secretWord.length();
            int tileW = (n > 10) ? 38 : 48;
            int gap = 8;
            int totalW = n * tileW + (n - 1) * gap;
            int startX = 405 + (565 - totalW) / 2;
            for (int i = 0; i < n; i++) {
                Rectangle tile = { (float)(startX + i * (tileW + gap)), 215, (float)tileW, 60 };
                DrawCard(tile, TILE_MINT, (shownWord[i] != '_') ? SUN_ORANGE : LEAF_GREEN, 0.22f);
                if (shownWord[i] != '_') {
                    char letter[2] = { shownWord[i], '\0' };
                    DrawCenteredClean(letter, tile.x + tileW / 2.0f, 224, 38, TXT_DARK);
                } else {
                    DrawLineEx({ tile.x + 10, tile.y + 46 }, { tile.x + tileW - 10, tile.y + 46 }, 3.0f, LEAF_GREEN);
                }
            }

            DrawCenteredClean(compStatus.c_str(), 687, 320, 25, compDone ? LEAF_GREEN : TXT_DARK);
            string wrongDisp = "Wrong Guesses: " + (wrongLettersStr.empty() ? "None" : wrongLettersStr);
            DrawCenteredClean(wrongDisp.c_str(), 687, 372, 23, CORAL_RED);

            if (compDone) {
                if (GuiButton({ 240, 560, 240, 62 }, "Play Again", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 25)) {
                    currentScreen = SCR_COMP_PICK;
                }
                if (GuiButton({ 520, 560, 240, 62 }, "Main Menu", LEAF_GREEN, LEAF_HOVER, LEAF_DARK, 25)) {
                    currentScreen = SCR_MENU;
                }
            } else {
                DrawCenteredClean("Computer is guessing automatically...", W / 2, 578, 25, TXT_DARK);
            }
        }

        // ==================== 8. STATS & SCOREBOARD ====================
        else if (currentScreen == SCR_STATS) {
            DrawCenteredOutlined("Stats & Scoreboard", W / 2, 40, 48, LEAF_GREEN);
            DrawLineEx({ W / 2.0f - 200.0f, 92.0f }, { W / 2.0f + 200.0f, 92.0f }, 3.0f, SUN_ORANGE);

            DrawCard({ 80,  125, 260, 125 }, CARD_CREAM, SUN_ORANGE);
            DrawCenteredClean("Games Played", 210, 145, 23, TXT_MUTED);
            DrawCenteredOutlined(TextFormat("%d", played), 210, 180, 48, SUN_ORANGE);

            DrawCard({ 370, 125, 260, 125 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredClean("Games Won", 500, 145, 23, TXT_MUTED);
            DrawCenteredOutlined(TextFormat("%d", win), 500, 180, 48, LEAF_GREEN);

            DrawCard({ 660, 125, 260, 125 }, CARD_CREAM, SUN_ORANGE);
            DrawCenteredClean("Best Streak", 790, 145, 23, TXT_MUTED);
            DrawCenteredOutlined(TextFormat("%d", bestStreak), 790, 180, 48, SUN_ORANGE);

            DrawCard({ 200, 280, 600, 290 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredOutlined("Top 5 High Scores", W / 2, 300, 30, LEAF_GREEN);

            if (played == 0) {
                DrawCenteredClean("Play at least one game to see scores!", W / 2, 405, 24, TXT_MUTED);
            } else {
                for (int i = 0; i < 5; i++) {
                    int y = 350 + i * 40;
                    DrawCleanText(TextFormat("#%d", i + 1), 300, (float)y, 26, SUN_ORANGE);
                    DrawCleanText(TextFormat("%d pts", topScores[i]), 580, (float)y, 26, TXT_DARK);
                    DrawLineEx({ 280.0f, (float)(y + 34) }, { 720.0f, (float)(y + 34) }, 2.0f, MINT_WAVE);
                }
            }

            if (GuiButton({ 375, 600, 250, 56 }, "Back to Menu", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 25)) {
                currentScreen = SCR_MENU;
            }
        }

        // ==================== 9. QUIT CONFIRMATION ====================
        else if (currentScreen == SCR_QUIT_CONFIRM) {
            DrawCard({ 220, 200, 560, 280 }, CARD_CREAM, LEAF_GREEN);
            DrawCenteredOutlined("Think Again!", W / 2, 238, 42, SUN_ORANGE);
            DrawCenteredClean("Do you really wanna quit our cool game?", W / 2, 298, 25, TXT_DARK);

            if (GuiButton({ 275, 365, 205, 62 }, "No, Play!", SUN_ORANGE, ORANGE_HOVER, ORANGE_DARK, 25)) {
                currentScreen = SCR_MENU;
            }
            if (GuiButton({ 520, 365, 205, 62 }, "Yes, Quit", CORAL_RED, { 252, 96, 96, 255 }, RED_DARK, 25)) {
                shouldExit = true;
            }
        }

        EndDrawing();
    }

    if (customFontLoaded) UnloadFont(gameFont);
    CloseWindow();
    return 0;
}