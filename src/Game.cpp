
#include "Game.h"
#include "SFML/Network/Packet.hpp"
#include "Tile.h"
#include <cstddef>
#include <iostream>
#include <vector>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  
}

Game::~Game()
{
    
}

bool Game::init()
{
    board = std::make_shared<Board>(window);
    board->init();   

    font1 = std::make_unique<sf::Font>();
    if (!font1->openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
    {
        std::cout << "Font not loaded\n";
    }

    host_text = std::make_unique<sf::Text>(*font1);
    join_text = std::make_unique<sf::Text>(*font1);

    host_text->setFont(*font1);
    host_text->setString("Host Game");
    host_text->setPosition({ 900, 100 });
    host_text->setCharacterSize(60);

    join_text->setFont(*font1);
    join_text->setString("Join Game");
    join_text->setPosition({ 900, 300 });
    join_text->setCharacterSize(60);

    return true;
}

void Game::update(float dt)
{
    std::vector<Move> moves = board->update();
    if (!moves.empty())
    {
        if (server != nullptr)
        {
            sf::Packet packet = server->packData("", moves.back().origin, moves.back().destination);
            server->sendMove(packet);
        }
        else if (client != nullptr)
        {
            sf::Packet packet = client->packData("", moves.back().origin, moves.back().destination);
            client->sendMove(packet);
        }
    }
}

void Game::render()
{
    board->render();    
    window.draw(*host_text);
    window.draw(*join_text);
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{   
    if (game_state == MENU)
    {
        if (host_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            board->assignPlayerNumber(0);
            game_state = GAME;
            std::cout << "Creating Sever\n";
            server = std::make_unique<Server>(board);
            server->init();
            std::thread server_thread([&] {server->run();});
            server_thread.detach();
        }
        else if (join_text->getGlobalBounds().contains(sf::Vector2f(event->position)))
        {
            board->assignPlayerNumber(1);
            game_state = GAME;
            std::cout << "Attempting connection to server\n";
            client = std::make_unique<Client>(board);
            client->connect();
            std::thread client_thread([&] {client->run();});
            client_thread.detach();
        }
    }

    board->mouseButtonPressed(event);
}

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
    board->mouseButtonReleased(event);    
}

void Game::keyPressed(const sf::Event::KeyPressed* event)
{

}

void Game::keyReleased(const sf::Event::KeyReleased* event)
{

}

void Game::mouseMoved(const sf::Event::MouseMoved* event)
{
    board->mouseMoved(event);
}




