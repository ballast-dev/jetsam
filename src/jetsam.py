import functools
import os, signal
from detacher import detach

__all__ = {
    "daemon", 
    "detach", 
    "set_daemons_logfile",
    "wipe_daemons_logfile"
}

__JETSAM_LOG = "/tmp/jetsam.log"


def daemon(log=__JETSAM_LOG) -> None:
    """
    Decorator to detach function from Python interpreter
    Spawns a new python interpreter to run function within
    """
    # double wrap for arguments 
    def wrapping(func):
        @functools.wraps(func)
        def wrapped():
            detach(func, func.__name__, log)
        return wrapped 
    return wrapping


def set_daemons_logfile(logfile: str) -> None:
    global __JETSAM_LOG
    __JETSAM_LOG = logfile

def wipe_daemons_logfile() -> None:
    global __JETSAM_LOG
    os.remove(__JETSAM_LOG)

def end_daemon(func) -> None:
    global __JETSAM_LOG
    with open(__JETSAM_LOG, "r") as f:
        (func_name, pid) = f.readline().split(":")
        if (func_name == func.__name__):
            os.kill(int(pid), signal.SIGTERM)
