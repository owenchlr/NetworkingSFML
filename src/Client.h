#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <memory>
#include <thread>
#include "Board.h"

class Client
{
	public:
		Client(std::shared_ptr<Board> _board);
		void connect();
		void input();
		void run();
		std::atomic<bool> running = false;
		std::atomic<bool> connected = false;

		sf::Packet packData(std::string _string = "", sf::Vector2f _origin = {0, 0}, sf::Vector2f _destination = {0, 0}) const;
		void unpackData(sf::Packet _packet, std::string & _string, sf::Vector2f & _origin, sf::Vector2f & _destination);

	private:
		std::unique_ptr<sf::TcpSocket> socket;
		
		std::shared_ptr<Board> board;
};