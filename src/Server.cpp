#include "Server.h"
#include "SFML/Network/Packet.hpp"
#include "SFML/Network/Socket.hpp"
#include "SFML/Network/TcpSocket.hpp"
#include <memory>
#include <mutex>


Server::Server(std::shared_ptr<Board> _board) : board(_board)
{

}

void Server::init()
{
	if (listener == nullptr)
	{
		listener = std::make_unique<sf::TcpListener>();
	}
	
	if (listener->listen(53000) != sf::Socket::Status::Done)
	{
		std::cout << "Couldn't bind listener to port 53000\n";
	}
}

void Server::run()
{
	std::thread input_thread([&] {input(); });
	input_thread.detach();

	while (running)
	{
		sf::TcpSocket & c_sock = *connections.emplace_back(std::make_unique<sf::TcpSocket>());

		if (listener->accept(c_sock) != sf::Socket::Status::Done)
		{
			connections.pop_back();
			std::cout << "Connection failed on server side\n";
			continue;
		}

		std::cout << "Client connected @ " << c_sock.getRemotePort() << "\n";

		workers.emplace_back([&] {
			listen(c_sock);
			std::cout << "Disconnect detected\n";
			std::lock_guard<std::mutex> lck(mutex);

			for (int i = 0; i < connections.size(); i++)
			{
				if (connections[i]->getRemotePort() == c_sock.getRemotePort())
				{
					connections.erase(std::next(connections.begin(), i));
					break;
				}
			}
		});
	}
}

void Server::input()
{
	while (running)
	{
		std::string str;
		std::getline(std::cin, str);
		std::cin.clear();

		sf::Packet packet = packData(str);

		std::lock_guard<std::mutex> lck(mutex);
		for (std::unique_ptr<sf::TcpSocket> & connection : connections)
		{
			connection->send(packet);
		}
	}
}

void Server::listen(sf::TcpSocket & c_socket)
{
	bool continue_receiving = true;

	while (continue_receiving)
	{
		sf::Packet packet;
		sf::Socket::Status status = c_socket.receive(packet);

		if (status == sf::Socket::Status::Disconnected)
		{
			continue_receiving = false;
			std::cout << "Disconnected\n";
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

			relay(packet, c_socket);
		}
	}

	c_socket.disconnect();
}

void Server::relay(sf::Packet & packet, sf::TcpSocket & c_socket)
{
	std::lock_guard < std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket> & connection : connections)
	{
		if (connection->getRemotePort() != c_socket.getRemotePort())
		{
			connection->send(packet);
		}
	}
}

sf::Packet Server::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination) const
{
	sf::Packet packet;
	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
	return packet;
}

void Server::unpackData(sf::Packet _packet, std::string & _string, sf::Vector2f & _origin, sf::Vector2f & _destination)
{
	_packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
}

void Server::sendMove(sf::Packet packet)
{
	std::lock_guard<std::mutex> lck(mutex);

	for (std::unique_ptr<sf::TcpSocket> & connection : connections)
	{
		connection->send(packet);
	}
}