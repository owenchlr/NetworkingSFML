// #include "PacketHandling.h"

// sf::Packet PacketHandling::packData(std::string _string, sf::Vector2f _origin, sf::Vector2f _destination)
// {
//     sf::Packet packet;
// 	packet << _string << _origin.x << _origin.y << _destination.x << _destination.y;
// 	return packet;
// }

// void PacketHandling::unpackData(sf::Packet & _packet, std::string & _string, sf::Vector2f & _origin, sf::Vector2f & _destination)
// {
//     _packet >> _string >> _origin.x >> _origin.y >> _destination.x >> _destination.y;
// }