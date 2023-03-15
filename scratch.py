from daemonizer import daemonize
import time
import logging


def stuff():
    logging.basicConfig(filename="logfile", level=logging.DEBUG, filemode="w+")
    while True:
        time.sleep(1)
        logging.debug("logging?....")


print(daemonize("pidfile", stuff))
print("done")