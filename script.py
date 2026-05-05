# -*- coding: utf-8 -*-
# import socket
# import threading
# import time
# import random
# import string



# HOST = "127.0.0.1"
# PORT = 51000
# PASSWORD = "dd"   # set to "" if not required

# NUM_CLIENTS = 100        # number of concurrent clients
# MESSAGES_PER_CLIENT = 20
# DELAY_BETWEEN_MSGS = 0.001


# def random_nick():
#     return "user_" + ''.join(random.choices(string.ascii_lowercase + string.digits, k=6))


# def send(sock, msg):
#     try:
#         sock.sendall((msg + "\r\n").encode())
#     except:
#         pass


# def receive(sock):
#     try:
#         sock.settimeout(0.2)
#         data = sock.recv(4096)
#         if data:
#             print(data.decode(errors="ignore"))
#     except:
#         pass


# def client_worker(client_id):
#     nick = random_nick()
#     channel = "#stress"

#     try:
#         sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
#         sock.connect((HOST, PORT))

#         # Registration
#         if PASSWORD:
#             send(sock, f"PASS {PASSWORD}")
#         send(sock, f"NICK {nick}")
#         send(sock, f"USER {nick} 0 * :Stress Tester {client_id}")

#         time.sleep(0.2)
#         receive(sock)

#         # Join channel
#         send(sock, f"JOIN {channel}")
#         time.sleep(0.2)

#         # Spam messages
#         for i in range(MESSAGES_PER_CLIENT):
#             msg = f"PRIVMSG {channel} :client {client_id} msg {i}"
#             send(sock, msg)
#             time.sleep(DELAY_BETWEEN_MSGS)

#         # Optional: ping test
#         send(sock, "PING :stress_test")

#         time.sleep(0.2)
#         receive(sock)

#         send(sock, "QUIT :bye")
#         sock.close()

#     except Exception as e:
#         print(f"[Client {client_id}] Error: {e}")


# def main():
#     threads = []

#     start_time = time.time()

#     for i in range(NUM_CLIENTS):
#         t = threading.Thread(target=client_worker, args=(i,))
#         t.start()
#         threads.append(t)
#         time.sleep(0.05)  # slight stagger to avoid instant spike

#     for t in threads:
#         t.join()

#     end_time = time.time()

#     print("\n=== Stress Test Finished ===")
#     print(f"Clients: {NUM_CLIENTS}")
#     print(f"Messages per client: {MESSAGES_PER_CLIENT}")
#     print(f"Total messages: {NUM_CLIENTS * MESSAGES_PER_CLIENT}")
#     print(f"Duration: {end_time - start_time:.2f}s")


# if __name__ == "__main__":
#     main()




# import socket
# import threading
# import time
# import random
# import string

# HOST = "127.0.0.1"
# PORT = 51000
# PASSWORD = "dd"   # predefined

# NUM_CLIENTS = 500
# MESSAGES_PER_CLIENT = 5


# def random_suffix():
#     return ''.join(random.choices(string.ascii_lowercase + string.digits, k=4))


# def send(sock, msg):
#     try:
#         sock.sendall((msg + "\r\n").encode())
#     except:
#         pass


# def receive(sock):
#     try:
#         sock.settimeout(0.005)
#         data = sock.recv(4096)
#         if data:
#             print(data.decode(errors="ignore"))
#     except:
#         pass


# def client_worker(client_id, base_nick, base_user):
#     nick = f"{base_nick}_{client_id}_{random_suffix()}"
#     user = f"{base_user}_{client_id}"
#     channel = "#stress"

#     try:
#         sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
#         sock.connect((HOST, PORT))

#         print(f"[Client {client_id}] Connected")

#         # PASS (auto)
#         if PASSWORD:
#             send(sock, f"PASS {PASSWORD}")

#         # Interactive-based values
#         send(sock, f"NICK {nick}")
#         send(sock, f"USER {user} 0 * :{user}")

#         time.sleep(0.2)
#         receive(sock)

#         # Join channel
#         send(sock, f"JOIN {channel}")
#         time.sleep(0.2)

#         # Send messages
#         for i in range(MESSAGES_PER_CLIENT):
#             msg = f"PRIVMSG {channel} :[{nick}] msg {i}"
#             send(sock, msg)
#             time.sleep(0.1)

#         send(sock, "QUIT :bye")
#         sock.close()

#         print(f"[Client {client_id}] Done")

#     except Exception as e:
#         print(f"[Client {client_id}] Error: {e}")


# def main():
#     print("=== IRC Multi-Client Tester ===\n")

#     # Interactive input once
#     base_nick = input("Enter base NICK: ")
#     base_user = input("Enter base USER: ")

#     threads = []

#     for i in range(NUM_CLIENTS):
#         t = threading.Thread(target=client_worker, args=(i, base_nick, base_user))
#         t.start()
#         threads.append(t)
#         time.sleep(0.05)

#     for t in threads:
#         t.join()

#     print("\n=== Test Finished ===")


# if __name__ == "__main__":
#     main()


# import socket
# import threading
# import time
# import random
# import string

# HOST = "127.0.0.1"
# PORT = 51000
# PASSWORD = "dd"   # set "" if not needed

# NUM_CLIENTS = 10
# MESSAGES_PER_CLIENT = 5


# def random_suffix():
#     return ''.join(random.choices(string.ascii_lowercase + string.digits, k=4))


# def send(sock, msg):
#     try:
#         sock.sendall((msg + "\r\n").encode())
#     except:
#         pass


# def wait_for_registration(sock, client_id):
#     buffer = ""

#     try:
#         sock.settimeout(5)

#         while True:
#             data = sock.recv(4096).decode(errors="ignore")
#             if not data:
#                 break

#             buffer += data
#             print(f"[Client {client_id}] {data.strip()}")

#             # IRC welcome message (RPL_WELCOME = 001)
#             if " 001 " in buffer:
#                 return True

#     except Exception as e:
#         print(f"[Client {client_id}] Registration error: {e}")

#     return False


# def client_worker(client_id, base_nick, base_user):
#     nick = f"{base_nick}_{client_id}_{random_suffix()}"
#     user = f"{base_user}_{client_id}"
#     channel = "#stress"

#     try:
#         sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
#         sock.connect((HOST, PORT))

#         print(f"[Client {client_id}] Connected")

#         # Send registration
#         if PASSWORD:
#             send(sock, f"PASS {PASSWORD}")

#         send(sock, f"NICK {nick}")
#         send(sock, f"USER {user} 0 * :{user}")

#         # ✅ Wait for full registration
#         if not wait_for_registration(sock, client_id):
#             print(f"[Client {client_id}] Failed to register")
#             sock.close()
#             return

#         # Now safe to continue
#         send(sock, f"JOIN {channel}")
#         time.sleep(0.2)

#         # Send messages
#         for i in range(MESSAGES_PER_CLIENT):
#             msg = f"PRIVMSG {channel} :[{nick}] msg {i}"
#             send(sock, msg)
#             time.sleep(0.1)

#         send(sock, "QUIT :bye")
#         sock.close()

#         print(f"[Client {client_id}] Done")

#     except Exception as e:
#         print(f"[Client {client_id}] Error: {e}")


# def main():
#     print("=== IRC Multi-Client Tester ===\n")

#     # Interactive input
#     base_nick = input("Enter base NICK: ")
#     base_user = input("Enter base USER: ")

#     threads = []

#     for i in range(NUM_CLIENTS):
#         t = threading.Thread(target=client_worker, args=(i, base_nick, base_user))
#         t.start()
#         threads.append(t)
#         time.sleep(0.05)

#     for t in threads:
#         t.join()

#     print("\n=== Test Finished ===")


# if __name__ == "__main__":
#     main()



# import socket
# import threading
# import time

# HOST = "127.0.0.1"
# PORT = 51000
# PASSWORD = "dd"   # set "" if not needed

# NUM_CLIENTS = 100
# MESSAGES_PER_CLIENT = 5


# def send(sock, msg):
#     try:
#         sock.sendall((msg + "\r\n").encode())
#     except:
#         pass


# def wait_for_registration(sock, client_id):
#     buffer = ""

#     try:
#         sock.settimeout(5)

#         while True:
#             data = sock.recv(4096).decode(errors="ignore")
#             if not data:
#                 break

#             buffer += data
#             print(f"[Client {client_id}] {data.strip()}")

#             if " 001 " in buffer:  # welcome message
#                 return True

#     except Exception as e:
#         print(f"[Client {client_id}] Registration error: {e}")

#     return False


# def client_worker(client_id, base_nick, base_user):
#     # ✅ Sequential nicknames: test, test1, test2...
#     nick = base_nick if client_id == 0 else f"{base_nick}{client_id}"
#     user = f"{base_user}{client_id}"
#     channel = "#stress"

#     try:
#         sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
#         sock.connect((HOST, PORT))

#         print(f"[Client {client_id}] Connected as {nick}")

#         # Registration
#         if PASSWORD:
#             send(sock, f"PASS {PASSWORD}")

#         send(sock, f"NICK {nick}")
#         send(sock, f"USER {user} 0 * :{user}")

#         # Wait for full registration
#         if not wait_for_registration(sock, client_id):
#             print(f"[Client {client_id}] Failed to register")
#             sock.close()
#             return

#         # Join channel
#         send(sock, f"JOIN {channel}")
#         time.sleep(0.2)

#         # Send messages
#         for i in range(MESSAGES_PER_CLIENT):
#             msg = f"PRIVMSG {channel} :[{nick}] msg {i}"
#             send(sock, msg)
#             time.sleep(0.1)

#         send(sock, "QUIT :bye")
#         sock.close()

#         print(f"[Client {client_id}] Done")

#     except Exception as e:
#         print(f"[Client {client_id}] Error: {e}")


# def main():
#     print("=== IRC Multi-Client Tester ===\n")

#     base_nick = input("Enter base NICK (e.g. test): ")
#     base_user = input("Enter base USER (e.g. user): ")

#     threads = []

#     for i in range(NUM_CLIENTS):
#         t = threading.Thread(target=client_worker, args=(i, base_nick, base_user))
#         t.start()
#         threads.append(t)
#         time.sleep(0.05)

#     for t in threads:
#         t.join()

#     print("\n=== Test Finished ===")


# if __name__ == "__main__":
#     main()


# -*- coding: utf-8 -*-

import socket
import threading
import time

HOST = "127.0.0.1"
PORT = 51000
PASSWORD = "dd"

NUM_CLIENTS = 1000
MESSAGES_PER_CLIENT = 20
DELAY_BETWEEN_MSGS = 0.001


# ✅ Same logic as your server
def is_valid_nick(nick):
    if not nick:
        return False

    if nick[0] == '#' or nick[0] == ':' or nick[0].isdigit():
        return False

    for c in nick:
        if c.isalnum():
            continue
        if c in "[]{}\\|":
            continue
        return False

    return True


def send(sock, msg):
    try:
        sock.sendall((msg + "\r\n").encode())
    except:
        pass


def wait_for_registration(sock):
    buffer = ""
    sock.settimeout(5)

    try:
        while True:
            data = sock.recv(4096).decode(errors="ignore")
            if not data:
                break

            buffer += data

            if " 001 " in buffer:
                return True
    except:
        pass

    return False


def client_worker(client_id, base_nick, base_user):
    # ✅ Generate strict nicknames
    nick = base_nick if client_id == 0 else f"{base_nick}{client_id}"
    user = f"{base_user}{client_id}"
    channel = "#stress"

    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.connect((HOST, PORT))

        print(f"[Client {client_id}] Using nick: {nick}")

        # Registration
        if PASSWORD:
            send(sock, f"PASS {PASSWORD}")

        send(sock, f"NICK {nick}")
        send(sock, f"USER {user} 0 * :{user}")

        if not wait_for_registration(sock):
            print(f"[Client {client_id}] Registration failed")
            sock.close()
            return

        # Join channel
        send(sock, f"JOIN {channel}")
        time.sleep(0.1)

        # Spam messages
        for i in range(MESSAGES_PER_CLIENT):
            msg = f"PRIVMSG {channel} :{nick} msg {i}"
            send(sock, msg)
            time.sleep(DELAY_BETWEEN_MSGS)

        send(sock, "QUIT :bye")
        sock.close()

    except Exception as e:
        print(f"[Client {client_id}] Error: {e}")


def main():
    print("=== IRC Stress Tester (Strict Nicknames) ===\n")

    # 🔥 Get valid nickname
    while True:
        base_nick = input("Enter base nickname: ")
        if is_valid_nick(base_nick):
            break
        print("❌ Invalid nickname (check your server rules)")

    base_user = input("Enter base username: ")

    threads = []
    start_time = time.time()

    for i in range(NUM_CLIENTS):
        t = threading.Thread(target=client_worker, args=(i, base_nick, base_user))
        t.start()
        threads.append(t)
        time.sleep(0.02)  # smoother ramp

    for t in threads:
        t.join()

    end_time = time.time()

    print("\n=== Stress Test Finished ===")
    print(f"Clients: {NUM_CLIENTS}")
    print(f"Total messages: {NUM_CLIENTS * MESSAGES_PER_CLIENT}")
    print(f"Duration: {end_time - start_time:.2f}s")


if __name__ == "__main__":
    main()