#include "network.h"
#include <enet/enet.h>

void Network::startNetwork() {
    if (enet_initialize() != 0) {
        // Fehler beim Start
    }

    ENetAddress address;
    address.host = ENET_HOST_ANY; // Auf allen Netzwerkinterfaces lauschen
    address.port = 1234;          // Beliebiger freier Port

    ENetHost* server = enet_host_create(
        &address, // Eigene Adresse zum Binden
        1,        // Max. gleichzeitige Verbindungen (z. B. 1 Gegner im 1v1, oder 32)
        2,        // Anzahl Kanäle (0 und 1)
        0, 0      // Bandbreiten-Limit (0 = unbegrenzt)
    );

    // Als CLIENT: bindet sich an keine feste Adresse (NULL)
    ENetHost* client = enet_host_create(NULL, 1, 2, 0, 0);

    // ... ganz am Programmende:
    enet_deinitialize();
}