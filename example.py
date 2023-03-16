from daemonizer import daemon, detach
import time
import logging

@daemon
def stuff():
    logging.basicConfig(
        filename="logfile", 
        level=logging.DEBUG, 
        filemode="w"
    )
    while True:
        time.sleep(1)
        logging.debug("I am running headless!")

def more_stuff():
    logging.basicConfig(
        filename="logfile2", 
        level=logging.DEBUG, 
        filemode="w"
    )
    while True:
        time.sleep(1)
        logging.debug("I am running headless again!")


stuff()
detach(more_stuff)

print("Functions is running in the background!")