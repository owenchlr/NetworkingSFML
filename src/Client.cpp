#include "Client.h"
#include "SFML/Network/Packet.hpp"
#include "SFML/System/String.hpp"
#include "SFML/System/Vector2.hpp"
#include <mutex>


Client::Client(std::shared_ptr<Board> _board) : board(_board)
{

}

void Client::connect()
{
	if (socket == nullptr)
	{
		socket = std::make_unique<sf::TcpSocket>();
	}

	if (socket->connect(*sf::IpAddress::fromString("127.0.0.1"), 53000) == sf::Socket::Status::Done)
	{
		std::cout << "You're connected\n";
		connected = true;
	}
	else
	{
		std::cout << "Failed to connect to 127.0.0.1::53000\n";
	}
}

void Client::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		sf::Packet packet = packData(str);
		
		if (connected)
		{
			socket->send(packet);
		}
	}
}

void Client::run()
{
	running = true;
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
		while (connected)
		{
			sf::Packet packet;
			sf::Socket::Status status = socket->receive(packet);

			if (status == sf::Socket::Status::Disconnected)
			{
				connected = false;
				std::cout << "Clean disconnection\n";
				socket->disconnect();
				break;
			}
			else
			{
				std::string string;
				sf::Vector2f origin;
				sf::Vector2f destination;

				unpackData(packet, string, origin, destination);

				if (string.length() > 0)
				{
					std::cout << string << "\n";
				}
				
				if (origin.x >= 0 && destination.x >= 0)
				{
					board->moveByCoords(origin, destination);
				}
			}
		}
	}
}

sf::Packet Client::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}

void Client::unpackData(sf::Packet _packet, std::string & _string, sf::Vector2f & _origin, sf::Vector2f & _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}

void Client::sendMove(sf::Packet packet)
{
	if (connected)
	{
		socket->send(packet);
	}
}