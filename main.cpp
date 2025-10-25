#include <SFML/Graphics.hpp> 
#include <SFML/System/Clock.hpp>
#include <SFML/Audio.hpp> 
#include <random> 
#include <vector> 
#include <string> 
#include <sstream> 
#include <fstream> 

const sf::Time INITIAL_TIME_PER_FRAME = sf::seconds(1.f / 10.f); 

// spawnFood (Değişiklik yok)
void spawnFood(sf::RectangleShape& food, std::mt19937& rng, const std::vector<sf::RectangleShape>& snakeBody)
{
    std::uniform_int_distribution<int> xDist(0, 39); 
    std::uniform_int_distribution<int> yDist(0, 29); 
    bool collision;
    do
    {
        collision = false;
        float x = static_cast<float>(xDist(rng) * 20);
        float y = static_cast<float>(yDist(rng) * 20);
        food.setPosition(sf::Vector2f(x, y)); 
        for (const auto& segment : snakeBody)
        {
            if (food.getPosition() == segment.getPosition())
            {
                collision = true; break;
            }
        }
    } while (collision); 
}

// resetGame (Değişiklik yok)
void resetGame(std::vector<sf::RectangleShape>& snakeBody, sf::Vector2f& velocity, 
               int& score, sf::Text& scoreText, sf::Time& timePerFrame) 
{
    snakeBody.clear();
    sf::RectangleShape initialHead;
    initialHead.setSize(sf::Vector2f(20.f, 20.f)); 
    initialHead.setFillColor(sf::Color::Green); 
    initialHead.setPosition(sf::Vector2f(400.f, 300.f));
    snakeBody.push_back(initialHead);
    velocity = sf::Vector2f(0.f, 0.f);
    score = 0;
    scoreText.setString("Skor: 0"); 
    timePerFrame = INITIAL_TIME_PER_FRAME; 
}

// Rekor Yükleme Fonksiyonu (DÜZELTİLDİ: 'return' eklendi)
int loadHighScore()
{
    std::ifstream file("highscore.txt");
    int highScore = 0; // Başlangıç değeri
    if (file.is_open())
    {
        file >> highScore; // Dosyadan oku
        file.close();
    }
    else
    {
        // Dosya yoksa oluştur ve 0 yaz
        std::ofstream outFile("highscore.txt");
        if (outFile.is_open())
        {
            outFile << 0;
            outFile.close();
        }
        // highScore zaten 0 olarak kaldı
    }
    return highScore; // <-- EKSİK OLAN SATIR EKLENDİ
}

// Rekor Kaydetme Fonksiyonu (Değişiklik yok)
void saveHighScore(int score)
{
    std::ofstream file("highscore.txt");
    if (file.is_open())
    {
        file << score;
        file.close();
    }
}


int main()
{
    // ... (Main başlangıcı, window, clock, font, text, ses yüklemeleri aynı) ...
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Yilan Oyunu!");
    sf::Clock clock; 
    sf::Time timePerFrame = INITIAL_TIME_PER_FRAME; 
    sf::Time timeSinceLastUpdate = sf::Time::Zero; 
    std::random_device rd; std::mt19937 rng(rd()); 
    sf::Font font; if (!font.openFromFile("arial.ttf")) { return -1; }
    int score = 0; int highScore = loadHighScore(); 
    sf::String scoreString("Skor: 0");
    sf::String highScoreString("Rekor: " + std::to_string(highScore)); 
    sf::String gameOverString(""); 
    sf::Text scoreText(font, scoreString, 24u); 
    scoreText.setFillColor(sf::Color::White); scoreText.setPosition(sf::Vector2f(10.f, 10.f)); 
    sf::Text highScoreText(font, highScoreString, 24u);
    highScoreText.setFillColor(sf::Color::Cyan); 
    sf::FloatRect textRect = highScoreText.getLocalBounds();
    highScoreText.setOrigin(sf::Vector2f(textRect.position.x + textRect.size.x, 0.f));
    highScoreText.setPosition(sf::Vector2f(790.f, 10.f)); 
    sf::Text gameOverText(font, gameOverString, 40u);
    gameOverText.setFillColor(sf::Color::Red);
    sf::SoundBuffer eatBuffer; if (!eatBuffer.loadFromFile("eat.wav")) { return -1; }
    sf::Sound eatSound(eatBuffer); 
    sf::SoundBuffer crashBuffer; if (!crashBuffer.loadFromFile("crash.wav")) { return -1; }
    sf::Sound crashSound(crashBuffer); 
    sf::Music music; if (!music.openFromFile("music.ogg")) { return -1; }
    music.setLooping(true); music.setVolume(50); music.play(); 

    std::vector<sf::RectangleShape> snakeBody;
    sf::Vector2f velocity; // Mevcut hareket yönü
    sf::Vector2f nextVelocity = {0.f, 0.f}; // Bir sonraki tick'te uygulanacak yön
    sf::RectangleShape food;
    bool isGameOver = false; 

    food.setSize(sf::Vector2f(20.f, 20.f)); food.setFillColor(sf::Color::Red); 
    
    // resetGame'i ve nextVelocity'yi sıfırlayan lambda
    auto fullResetGame = [&]() { 
        resetGame(snakeBody, velocity, score, scoreText, timePerFrame); 
        nextVelocity = {0.f, 0.f}; 
        spawnFood(food, rng, snakeBody); 
    };

    fullResetGame(); // Oyunu ilk kez başlat

    // Ana Oyun Döngüsü
    while (window.isOpen())
    {
        timeSinceLastUpdate += clock.restart();

        // Klavye girdilerini 'nextVelocity'e yaz
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) { window.close(); }
            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>())
            {
                if (!isGameOver) 
                {
                    sf::Vector2f proposedVelocity = velocity; 
                    switch (keyEvent->code)
                    {
                        case sf::Keyboard::Key::W: proposedVelocity = {0.f, -20.f}; break;
                        case sf::Keyboard::Key::S: proposedVelocity = {0.f, 20.f};  break;
                        case sf::Keyboard::Key::A: proposedVelocity = {-20.f, 0.f}; break;
                        case sf::Keyboard::Key::D: proposedVelocity = {20.f, 0.f};  break;
                        default: break; 
                    }
                    if (velocity == sf::Vector2f(0.f, 0.f) || 
                       (proposedVelocity.x != -velocity.x || proposedVelocity.y != -velocity.y)) 
                    {
                        nextVelocity = proposedVelocity;
                    }
                }
                else 
                {
                    if (keyEvent->code == sf::Keyboard::Key::R) 
                    {
                        isGameOver = false;
                        fullResetGame(); 
                        music.play(); 
                    }
                }
            }
        }

        // --- SABİT HIZDA GÜNCELLEME ---
        if (!isGameOver)
        {
            while (timeSinceLastUpdate > timePerFrame)
            {
                timeSinceLastUpdate -= timePerFrame;
                bool isGrowing = false; 

                // Yeni yönü uygula
                velocity = nextVelocity; 
                if (velocity == sf::Vector2f(0.f, 0.f)) continue; 

                // Yem Yeme Kontrolü
                sf::Vector2f nextHeadPos = snakeBody[0].getPosition() + velocity; 
                if (nextHeadPos == food.getPosition()) 
                {
                    isGrowing = true;
                    spawnFood(food, rng, snakeBody); 
                    score++; 
                    scoreText.setString("Skor: " + std::to_string(score));
                    eatSound.play(); 
                    if (score % 5 == 0) { timePerFrame *= 0.95f; }
                }

                // Kuyruğu Hareket Ettirme
                sf::Vector2f oldTailPos = snakeBody.back().getPosition(); 
                for (size_t i = snakeBody.size() - 1; i > 0; --i)
                {
                    snakeBody[i].setPosition(snakeBody[i-1].getPosition());
                }

                // Başı Hareket Ettirme
                snakeBody[0].move(velocity);

                // Büyüme
                if (isGrowing)
                {
                    sf::RectangleShape newSegment;
                    newSegment.setSize(sf::Vector2f(20.f, 20.f)); 
                    newSegment.setFillColor(sf::Color(0, 150, 0)); 
                    newSegment.setPosition(oldTailPos); 
                    snakeBody.push_back(newSegment);
                }
                
                // Game Over Kontrolleri
                sf::Vector2f headPos = snakeBody[0].getPosition(); 
                if (headPos.x < 0.f || headPos.x >= 800.f || headPos.y < 0.f || headPos.y >= 600.f)
                { isGameOver = true; }
                for (size_t i = 1; i < snakeBody.size(); ++i)
                {
                    if (headPos == snakeBody[i].getPosition())
                    { isGameOver = true; break; }
                }
                
                // Oyun Biterse
                if (isGameOver)
                {
                    velocity = sf::Vector2f(0.f, 0.f); nextVelocity = {0.f, 0.f}; 
                    for(auto& segment : snakeBody) { segment.setFillColor(sf::Color::Red); }
                    std::string endText = "Oyun Bitti! Skor: " + std::to_string(score) + "\nYeniden Baslamak Icin 'R' basin";
                    if (score > highScore)
                    {
                        highScore = score; saveHighScore(highScore); 
                        highScoreString = "Rekor: " + std::to_string(highScore);
                        highScoreText.setString(highScoreString);
                        textRect = highScoreText.getLocalBounds();
                        highScoreText.setOrigin(sf::Vector2f(textRect.position.x + textRect.size.x, 0.f));
                        highScoreText.setPosition(sf::Vector2f(790.f, 10.f)); 
                        endText = "YENI REKOR: " + std::to_string(highScore) + "\nYeniden Baslamak Icin 'R' basin";
                    }
                    gameOverText.setString(endText);
                    textRect = gameOverText.getLocalBounds();
                    gameOverText.setOrigin(sf::Vector2f(textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f));
                    gameOverText.setPosition(sf::Vector2f(800.f / 2.0f, 600.f / 2.0f));
                    music.stop(); 
                    crashSound.play(); 
                }
            }
        }

        // --- Çizim Bölümü ---
        window.clear(sf::Color::Black); 
        for (const auto& segment : snakeBody) { window.draw(segment); }
        window.draw(food); 
        window.draw(scoreText); 
        window.draw(highScoreText); 
        if (isGameOver) { window.draw(gameOverText); }
        window.display();
    }

    return 0;
}