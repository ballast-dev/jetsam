/* Heavily inspired by nix-processmgmt (MIT License)
 * https://github.com/svanderburg/nix-processmgmt/blob/master/webapp/daemonize.c
 */
#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>

// Both Linux and MacOS have /dev/null
#define DEV_NULL_PATH ("/dev/null")

/// NOTE: functions have external linkage by default. "static" == internal linkage 

// Similar to file descriptors, the daemon process also inherits the signal
// handler configuration of the caller process. If signal handlers have been
// altered, then the daemon process may behave in a non-standard and unpredictable
// way.
// 
// For example, the TERM signal handler could have been overridden so that the
// daemon no longer cleanly shuts down when it receives a TERM signal. As a
// countermeasure, the signal handlers must be reset to their default behavior.
//
static void reset_signal_handlers_to_default() {
    for (int i = 1; i < SIGRTMAX; i++) {
        // SIGKILL and SIGSTOP cannot be overridden
        if (i != SIGKILL && i != SIGSTOP) {
            signal(i, SIG_DFL);
        }
    }
}

// Resetting the signal mask
// It is also possible to completely block certain signals by adjusting
// the signal mask. The signal mask also gets inherited by the daemon
// from the calling process. To make a daemon act predictably, e.g. it
// should do a proper shutdown when it receives the TERM signal, it would
// be a good thing to reset the signal mask to the default configuration.
//
static bool clear_signal_mask() {
    sigset_t set;
    return ((sigemptyset(&set) == 0) && (sigprocmask(SIG_SETMASK, &set, NULL) == 0));
}

// Closing all file descriptors, except the standard ones: stdin, stdout, stderr
//
// Closing all, but the standard file descriptors, is a good practice, because the
// daemon process inherits all open files from the calling process
// (e.g. the shell session from which the daemon is invoked).
//
// Not closing any additional open file descriptors may cause the file descriptors
// to remain open for an indefinite amount of time, making it impossible to cleanly
// unmount the partition where these files may have been stored. Moreover, it also
// keeps file descriptors unnecessarily allocated.
//
// The daemon manual page describes two strategies to implement closing these
// non-standard file descriptors. On Linux, it is possible to iterate over the content
// of the: /proc/self/fd file. A portable, but less efficient, way is to iterate from
// file descriptor 3 to the value returned by getrlimit for RLIMIT_NOFILE.
//
static bool close_non_standard_file_descriptors() {
    struct rlimit rlim;
    int num_of_fds = getrlimit(RLIMIT_NOFILE, &rlim);

    if (num_of_fds == -1)
        return false;

    for (int i = 3; i < num_of_fds; i++) {
        close(i);
    }

    return true;
}

// Connecting /dev/null to standard input, output and error in the daemon process
// Since we have detached from the terminal, we should connect /dev/null to the
// standard file descriptors in the daemon process, because these file descriptors
// are still connected to the terminal from which we have detached.
//
static bool attach_standard_file_descriptors_to_null() {
    int null_fd_read;
    int null_fd_write;
    int retval;

    retval |= (null_fd_read = open(DEV_NULL_PATH, O_RDONLY)) != -1;
    retval |= (null_fd_write = open(DEV_NULL_PATH, O_WRONLY)) != -1;
    retval |= dup2(null_fd_read, STDIN_FILENO) != -1;
    retval |= dup2(null_fd_write, STDOUT_FILENO) != -1;
    retval |= dup2(null_fd_write, STDERR_FILENO) != -1;

    return retval;
}

static bool create_pid_file(char const *pid_path) {
    pid_t pid = getpid();
    char pid_num_str[10] = {'\0'};

    sprintf(pid_num_str, "%d\n", pid);

    // FILE *f = fopen(pid_path, "w");
    // if (fwrite(pid_num_str, sizeof(char), 10, f) != 10) {
    //     fprintf(stderr, ".... %m\n");
    //     return false;
    // }
    // fclose(f);

    int fd = open(pid_path, 
        O_CREAT | O_CLOEXEC | O_TRUNC | O_RDWR, // CLOEXEC useful when forking
        S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP // chmod 660
    );

    if (fd == -1) {
        return false;
    }

    if (write(fd, pid_num_str, strlen(pid_num_str)) == -1) {
        fprintf(stderr, "can't write\n");
        return false;
    }

    close(fd);
    return true;
}



PyObject *daemonize(PyObject *unused, PyObject *args) {
    char const *pid_path;
    PyObject *callback;

    // Receive a single argument which can be any Python object
    // note: the object's reference count is NOT increased (but it's pinned by
    // the argument tuple).
    if (!PyArg_ParseTuple(args, "sO", &pid_path, &callback)) {
        PyErr_SetString(PyExc_TypeError, "daemonize: incorrect arguments");
        return NULL;
    }

    // determine whether the object is in fact callable
    if (!PyCallable_Check(callback)) {
        PyErr_SetString(PyExc_TypeError, "daemonize: a function is required");
        return NULL;
    }

    if (!create_pid_file(pid_path)) {
        // journal::log(LOG_ERR, "Unable to create pid file: %s, %m", pid_path);
        PyErr_SetFromErrno(PyExc_PermissionError);
        // PyErr_SetString(PyExc_PermissionError,"daemonize: Unable to create pid file");
        return NULL;
    }

    // Py_InitializeEx(0);  // don't register signal handlers
    // PyObject *global_dict = PyModule_GetDict(PyImport_AddModule("__main__"));
    // PyObject *py_func = PyDict_GetItemString(global_dict, callback);
    PyObject *result = PyObject_CallObject(callback, NULL);
    if (!result) {
        PyErr_SetString(PyExc_ChildProcessError, "oh no...");
        return NULL;
    }

    Py_RETURN_TRUE; 
    // Py_FinalizeEx();
}


/**
 * daemonize will handle creating and ending the processes
 * normal returning from callback is enough
 *
 * @param pid_path: path to file to write process id to
 * @param callback: pointer to function to invoke once daemonized
 * @return void: the result of this call is program termination
 */

static PyObject *done_for(PyObject *unused, PyObject *args) {
    // char const *pid_path, void (*callback)()
    char const *pid_path;
    char const *callback;

    // Receive a single argument which can be any Python object
    // note: the object's reference count is NOT increased (but it's pinned by
    // the argument tuple).
    // if (!PyArg_ParseTuple(args, "sO", &pid_path, &callback)) {
    //     PyErr_SetString(PyExc_TypeError, "daemonize: incorrect arguments");
    //     return NULL;
    // }

    // // determine whether the object is in fact callable
    // if (!PyCallable_Check(callback)) {
    //     PyErr_SetString(PyExc_TypeError, "daemonize: a function is required");
    //     return NULL;
    // }

    if (!close_non_standard_file_descriptors()) {
        PyErr_SetString(PyExc_Exception, "daemonize: unable to close non standard fds");
        return NULL;
    }

    reset_signal_handlers_to_default();

    if (!clear_signal_mask()) {
        PyErr_SetString(PyExc_OSError, "daemonize: Unable to clear signal mask");
        return NULL;
    }

    pid_t pid = fork(); // from this point on (parent and child) are running

    if (pid < 0) {
        // syslog() and vsyslog()
        // sequence %m will be replaced by the error message string
        // strerror(errno).  The format string need not include a
        // terminating newline character.

        // journal::log(LOG_ERR, "Initial fork failed! %m");
        PyErr_SetString(PyExc_OSError, "daemonize: initial fork failed");
        return NULL;
    }

    if (pid > 0) {
        // the parent process which holds the pid of the child
        // who spawned, which is greater than 0
        exit(0); // terminate parent
    }

    if (pid == 0) { // CHILD process

        // Releases from "controlling" terminal (CTTY)
        if (setsid() == -1) {
            // journal::log(LOG_ERR, "Unable to set session ID in child, %m");
            PyErr_SetString(PyExc_OSError, "daemonize: unable to set session ID in child process");
            return NULL;
        }

        // Fork again!, so that the terminal can not be acquired again
        pid = fork();

        if (pid == 0) { // ANOTHER CHILD process

            // if (!attach_standard_file_descriptors_to_null()) {
            //     // journal::log(LOG_ERR, "Cannot attach standard fds to null, %m");
            //     PyErr_SetString(PyExc_OSError, "daemonize: Cannot attach standard fds to null");
            //     return NULL;
            // }

            // The umask (a setting that globally alters file permissions of newly created files)
            // may have been adjusted by the calling process, causing directories and files
            // created by the daemon to have unpredictable file permissions. As a countermeasure,
            // we should reset the umask to 0 with the following function call:
            umask(0);

            if (!create_pid_file(pid_path)) {
                // journal::log(LOG_ERR, "Unable to create pid file: %s, %m", pid_path);
                PyErr_SetFromErrno(PyExc_PermissionError);
                // PyErr_SetString(PyExc_PermissionError,"daemonize: Unable to create pid file");
                return NULL;
            }

            // Changing current working directory to / in the daemon process
            // The daemon process also inherits the current working directory
            // of the caller process. It may happen that the current working
            // directory refers to an external drive or partition. As a result,
            // it can no longer be cleanly unmounted while the daemon is running.
            // 
            // To prevent this from happening, we should change the current
            // working directory to the root folder, because that is the only
            // partition that is guaranteed to stay mounted while the system
            // is running:
            if (chdir("/") == -1) {
                // for errno.h "daemonize: unable to change directory to '/', %m");
                PyErr_SetString(PyExc_PermissionError, "daemonize: unable to change directory to '/'");
                return NULL;
            }

            // need to create a new python interpreter? 
            // Py_NewInterpreter();
            Py_InitializeEx(0);  // don't register signal handlers
            PyObject *global_dict = PyModule_GetDict(PyImport_AddModule("__main__"));
            PyObject *py_func = PyDict_GetItemString(global_dict, callback);
            PyObject *result = PyObject_CallFunction(py_func, NULL);
            if (!result) {
                PyErr_SetString(PyExc_ChildProcessError, "oh no...");
                return NULL;
            }

                PyErr_SetString(PyExc_Exception, "WORKED?");
                return NULL;
            
            Py_FinalizeEx();
            Py_CLEAR(result);
            // Py_RETURN_NONE;
            Py_RETURN_TRUE;
            // return PyLong_FromLong(23);
        }

        exit(0); // exit first child
    }
    // parent already terminated
}

static PyMethodDef daemonize_method[] = {
    {"daemonize", daemonize, METH_VARARGS, "Python interface for fputs C library function"},
    {NULL, NULL, 0, NULL}
};


static struct PyModuleDef daemonize_module = {
    PyModuleDef_HEAD_INIT,
    "daemonizer",
    "Detach from current process and spawn in the background",
    -1,
    daemonize_method
};

PyMODINIT_FUNC PyInit_daemonizer(void) {
    return PyModule_Create(&daemonize_module);
}
