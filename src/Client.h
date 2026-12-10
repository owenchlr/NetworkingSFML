#pragma once

#include <SFML/Network.hpp>
#include <iostream>
#include <atomic>
#include <thread>
#include "Board.h"

class Client
{
	public:
		void connect();
		void input();
		void run();
		std::atomic<bool> running = false;
		std::atomic<bool> connected = false;

	private:
		std::unique_ptr<sf::TcpSocket> socket;

		std::shared_ptr<Board> board;
};