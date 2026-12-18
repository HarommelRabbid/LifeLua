/**
 * @defgroup socket socket
 * @brief Sending and receiving data over the network (TCP and UDP)
 *
 * Sockets let your app talk directly to another device or server: a PC tool, another PS Vita, a game server, ...
 * There are two kinds:
 * * **TCP** (SCE_NET_IPPROTO_TCP): a connection between two sides. Data arrives complete and in order,
 *   but as a stream: one send can arrive split over several receives, or several sends in one receive.
 * * **UDP** (SCE_NET_IPPROTO_UDP): separate messages (datagrams) without a connection. Each message arrives whole,
 *   but may get lost or arrive out of order. A message can be at most about 64 KB.
 *
 * Every function that takes a socket as its first parameter can also be called as a method, e.g. `s:send(data)`.
 *
 * **Connecting to a server (TCP):**
 * @code
 * local s = socket.connect("example.com", 80)
 * s:send("GET / HTTP/1.0\r\nHost: example.com\r\n\r\n")
 * local reply = s:receive(4096)
 * s:close()
 * @endcode
 *
 * **Being the server:** socketꓸhost() opens a port, socketꓸaccept() gives you a socket for each device that connects.
 * Use socketꓸsetnonblocking() so your main loop keeps running while you wait:
 * @code
 * local server = socket.host(8080)
 * server:setnonblocking(true)
 * local client
 *
 * while true do
 *     if not client then
 *         client = server:accept()                   -- nil until someone connects
 *         if client then client:setnonblocking(true) end
 *     else
 *         local data = client:receive(1024)          -- nil while nothing has arrived
 *         if data then client:send("You said: "..data) end
 *     end
 *     draw.text(10, 10, client and "Connected" or "Waiting on port 8080...", color.new(255, 255, 255))
 *     draw.swapbuffers()
 * end
 * @endcode
 *
 * Wi-Fi must be connected first (see networkꓸwifi()).
 * @{
*/
/**
 * Connects to a server
 * @param host IP address (e.g. `"192.168.1.10"`) or host name (e.g. `"example.com"`)
 * @param port Port number
 * @param protocol SCE_NET_IPPROTO_TCP or SCE_NET_IPPROTO_UDP *(optional, default: SCE_NET_IPPROTO_TCP)*
 * @return The connected socket
 * @note Raises an error if the host name can't be found or the connection fails.
 * For UDP, "connecting" only sets where socketꓸsend() sends to.
*/
socket socketꓸconnect(string host, number port, SceNetProtocol protocol) {}
/**
 * Opens a port on the PS Vita so other devices can connect to it (TCP) or send messages to it (UDP)
 * @param port Port number
 * @param protocol SCE_NET_IPPROTO_TCP or SCE_NET_IPPROTO_UDP *(optional, default: SCE_NET_IPPROTO_TCP)*
 * @return The host socket. With TCP, get the connecting devices with socketꓸaccept().
 * With UDP, read messages with socketꓸreceivefrom() and answer with socketꓸsendto().
 * @note Raises an error if the port can't be opened, e.g. because something else is already using it.
*/
socket socketꓸhost(number port, SceNetProtocol protocol) {}
/**
 * Accepts a device connecting to a TCP host socket
 *
 * Method form: `server:accept()`
 * @param socket A TCP socket made with socketꓸhost()
 * @return A new socket connected to that device. If the host socket is non-blocking and nobody is connecting
 * right now, `nil`. Otherwise it waits until someone connects.
*/
socket socketꓸaccept(socket socket) {}
/**
 * Sends data over a connected socket
 *
 * Method form: `s:send(data, length)`
 * @param socket The socket
 * @param data The data to send (any bytes)
 * @param length Send only the first `length` bytes *(optional, default: all of it)*
 * @return The number of bytes actually sent. With TCP this can be less than you asked for;
 * send the rest in another call.
 * @note Raises an error if sending fails (e.g. the other side disconnected).
*/
number socketꓸsend(socket socket, string data, number length) {}
/**
 * Receives data from a connected socket
 *
 * Method form: `s:receive(length)`
 * @param socket The socket
 * @param length Maximum number of bytes to read at once *(optional, default: 1024)*
 * @return The data received, up to `length` bytes. `nil` if nothing has arrived yet (non-blocking sockets)
 * or if the other side closed the connection.
 * @note With TCP, data arrives as a stream, so collect the pieces until you have a whole message.
 * With UDP, any part of a message that doesn't fit in `length` is lost, so use a big enough length.
*/
string socketꓸreceive(socket socket, number length) {}
/**
 * Sends a UDP message to an address
 *
 * Method form: `s:sendto(data, host, port)`
 * @param socket A UDP socket
 * @param data The message (any bytes)
 * @param host IP address or host name to send it to
 * @param port Port to send it to
 * @return The number of bytes sent
*/
number socketꓸsendto(socket socket, string data, string host, number port) {}
/**
 * Receives a UDP message and tells you who sent it
 *
 * Method form: `s:receivefrom(length)`
 * @param socket A UDP socket
 * @param length Maximum size of the message *(optional, default: 1024)*
 * @return 3 values: the message, the sender's IP address and the sender's port.
 * `nil` if no message has arrived yet (non-blocking sockets).
 * @par Example:
 * @code
 * local s = socket.host(5000, SCE_NET_IPPROTO_UDP)
 * s:setnonblocking(true)
 * -- in the main loop:
 * local msg, ip, port = s:receivefrom(65536)
 * if msg then s:sendto("got it", ip, port) end
 * @endcode
*/
string socketꓸreceivefrom(socket socket, number length) {}
/**
 * Makes the socket's functions return right away instead of waiting.
 * Then socketꓸaccept(), socketꓸreceive() and socketꓸreceivefrom() return `nil` when there's nothing yet,
 * so you can call them every frame of your main loop.
 *
 * Method form: `s:setnonblocking(enable)`
 * @param socket The socket
 * @param enable `true` to not wait, `false` to wait (the default for new sockets)
*/
nil socketꓸsetnonblocking(socket socket, boolean enable) {}
/**
 * Allows a UDP socket to send to broadcast addresses (e.g. `"255.255.255.255"`), which reach every device on the
 * local network. Useful for finding other devices without knowing their address.
 *
 * Method form: `s:setbroadcast(enable)`
 * @param socket A UDP socket
 * @param enable `true` to allow broadcasting
*/
nil socketꓸsetbroadcast(socket socket, boolean enable) {}
/**
 * Closes a socket. Sockets are also closed automatically when they're no longer used.
 *
 * Method form: `s:close()`
 * @param socket The socket
*/
nil socketꓸclose(socket socket) {}

/** @name Protocols
 * Used with socketꓸconnect() and socketꓸhost()
 * @{ */
SceNetProtocol SCE_NET_IPPROTO_TCP; ///< TCP: a reliable connection
SceNetProtocol SCE_NET_IPPROTO_UDP; ///< UDP: separate messages without a connection
/** @} */
/** @} */
