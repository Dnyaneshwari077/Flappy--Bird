#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <ctime>
#include <cstdlib>

using namespace sf;

// ---------- Utility ----------
int loadHighScore() {
    std::ifstream in("highscore.txt");
    int hs = 0;
    if (in.good()) in >> hs;
    return hs;
}

void saveHighScore(int hs) {
    std::ofstream out("highscore.txt");
    out << hs;
}

// ---------- Funny roast generator ----------
std::string randomRoast() {
    std::vector<std::string> r = {
        "Bro got folded by a green pipe 💀",
        "Even a potato has better reflexes 😭",
        "Pipe said NO ENTRY for you 🚫",
        "You became an omelette 🥚",
        "Gravity wins again 😔"
    };
    return r[rand() % r.size()];
}

int main() {
    srand(time(nullptr));

    // ----------- Window -----------
    const int WIDTH = 450;
    const int HEIGHT = 650;

    RenderWindow window(VideoMode(WIDTH, HEIGHT), "Flappy Bird Level 5 (Sleek)");
    window.setFramerateLimit(60);

    // ----------- Background color -----------
    RectangleShape bg(Vector2f(WIDTH, HEIGHT));
    bg.setFillColor(Color(140, 200, 255)); // sky blue

    // ----------- Ground -----------
    RectangleShape ground(Vector2f(WIDTH, 120));
    ground.setFillColor(Color(230, 200, 160));
    ground.setPosition(0, HEIGHT - 120);

    // ----------- Bird -----------
    CircleShape bird(18);
    bird.setFillColor(Color::Yellow);
    float birdX = 100;
    float birdY = HEIGHT / 2;
    float velocity = 0;
    float gravity = 0.28f;
    float jumpPower = -6.5f;

    bird.setPosition(birdX, birdY);

    // ----------- Pipes -----------
    struct Pipe {
        RectangleShape top, bottom;
        float x;
        bool counted = false;
    };

    std::vector<Pipe> pipes;

    float gap = 190;      // easy mode
    float pipeSpeed = 2;  // slow for easy
    float pipeWidth = 70;

    auto spawnPipe = [&]() {
        float centerY = rand() % 250 + 200;

        Pipe p;
        p.x = WIDTH;

        p.top = RectangleShape(Vector2f(pipeWidth, centerY - gap / 2));
        p.top.setPosition(p.x, 0);
        p.top.setFillColor(Color(80, 200, 120));

        p.bottom = RectangleShape(Vector2f(pipeWidth, HEIGHT - (centerY + gap / 2)));
        p.bottom.setPosition(p.x, centerY + gap / 2);
        p.bottom.setFillColor(Color(80, 200, 120));

        pipes.push_back(p);
    };

    int frame = 0;
    int score = 0;
    int highscore = loadHighScore();
    bool gameOver = false;
    std::string roastMessage = "";

    // ----------- Font -----------
    Font font;
    font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf");

    Text scoreText("", font, 40);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition(20, 15);

    Text highText("", font, 22);
    highText.setFillColor(Color::White);
    highText.setPosition(290, 20);

    Text gameOverText("", font, 32);
    gameOverText.setFillColor(Color::Red);
    gameOverText.setPosition(40, HEIGHT / 2 - 100);

    Text instruction("Press SPACE to start", font, 26);
    instruction.setFillColor(Color::White);
    instruction.setPosition(90, HEIGHT / 2 - 40);

    bool started = false;

    // ----------- Main Loop -----------
    while (window.isOpen()) {
        Event e;
        while (window.pollEvent(e)) {
            if (e.type == Event::Closed)
                window.close();

            if (!gameOver && e.type == Event::KeyPressed && e.key.code == Keyboard::Space) {
                if (!started) {
                    started = true;
                }
                velocity = jumpPower;
            }

            if (gameOver && e.type == Event::KeyPressed && e.key.code == Keyboard::R) {
                // RESET
                pipes.clear();
                birdY = HEIGHT / 2;
                velocity = 0;
                score = 0;
                started = false;
                gameOver = false;
            }
        }

        if (started && !gameOver) {
            // ---- Bird physics ----
            velocity += gravity;
            birdY += velocity;
            bird.setPosition(birdX, birdY);

            // ---- Pipes spawn ----
            frame++;
            if (frame % 120 == 0)
                spawnPipe();

            // ---- Move pipes ----
            for (auto &p : pipes) {
                p.x -= pipeSpeed;
                p.top.setPosition(p.x, p.top.getPosition().y);
                p.bottom.setPosition(p.x, p.bottom.getPosition().y);

                // count score
                if (!p.counted && p.x + pipeWidth < birdX) {
                    score++;
                    p.counted = true;
                }
            }

            // ---- Remove off-screen pipes ----
            if (!pipes.empty() && pipes.front().x < -pipeWidth - 50)
                pipes.erase(pipes.begin());

            // ---- Collision check ----
            FloatRect b = bird.getGlobalBounds();

            if (birdY > HEIGHT - 120 || birdY < 0)
                gameOver = true;

            for (auto &p : pipes) {
                if (b.intersects(p.top.getGlobalBounds()) ||
                    b.intersects(p.bottom.getGlobalBounds())) {
                    gameOver = true;
                }
            }

            if (gameOver) {
                roastMessage = randomRoast();

                if (score > highscore) {
                    highscore = score;
                    saveHighScore(highscore);
                }

                gameOverText.setString(
                    "GAME OVER!\n" + roastMessage + "\nScore: " +
                    std::to_string(score) + "\nHigh Score: " +
                    std::to_string(highscore) + "\n\nPress R to Restart"
                );
            }
        }

        // ----------- Drawing -----------
        window.clear();

        window.draw(bg);

        for (auto &p : pipes) {
            window.draw(p.top);
            window.draw(p.bottom);
        }

        window.draw(ground);
        window.draw(bird);

        if (!started && !gameOver)
            window.draw(instruction);

        if (!gameOver) {
            scoreText.setString(std::to_string(score));
            window.draw(scoreText);

            highText.setString("Best: " + std::to_string(highscore));
            window.draw(highText);
        }

        if (gameOver)
            window.draw(gameOverText);

        window.display();
    }

    return 0;
}

