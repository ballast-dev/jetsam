# ▓█████▄  ▄▄▄      ▓█████  ███▄ ▄███▓ ▒█████   ███▄    █  ██▓▒███████▒▓█████  ██▀███  
# ▒██▀ ██▌▒████▄    ▓█   ▀ ▓██▒▀█▀ ██▒▒██▒  ██▒ ██ ▀█   █ ▓██▒▒ ▒ ▒ ▄▀░▓█   ▀ ▓██ ▒ ██▒
# ░██   █▌▒██  ▀█▄  ▒███   ▓██    ▓██░▒██░  ██▒▓██  ▀█ ██▒▒██▒░ ▒ ▄▀▒░ ▒███   ▓██ ░▄█ ▒
# ░▓█▄   ▌░██▄▄▄▄██ ▒▓█  ▄ ▒██    ▒██ ▒██   ██░▓██▒  ▐▌██▒░██░  ▄▀▒   ░▒▓█  ▄ ▒██▀▀█▄  
# ░▒████▓  ▓█   ▓██▒░▒████▒▒██▒   ░██▒░ ████▓▒░▒██░   ▓██░░██░▒███████▒░▒████▒░██▓ ▒██▒
#  ▒▒▓  ▒  ▒▒   ▓▒█░░░ ▒░ ░░ ▒░   ░  ░░ ▒░▒░▒░ ░ ▒░   ▒ ▒ ░▓  ░▒▒ ▓░▒░▒░░ ▒░ ░░ ▒▓ ░▒▓░
#  ░ ▒  ▒   ▒   ▒▒ ░ ░ ░  ░░  ░      ░  ░ ▒ ▒░ ░ ░░   ░ ▒░ ▒ ░░░▒ ▒ ░ ▒ ░ ░  ░  ░▒ ░ ▒░
#  ░ ░  ░   ░   ▒      ░   ░      ░   ░ ░ ░ ▒     ░   ░ ░  ▒ ░░ ░ ░ ░ ░   ░     ░░   ░ 
#    ░          ░  ░   ░  ░       ░       ░ ░           ░  ░    ░ ░       ░  ░   ░     
#  ░                                                          ░                        
from setuptools import setup, Extension

setup(name="daemonizer",
      version="0.1.0",
      description="Takes a function and daemonizes it",
      author="Tony B",
      author_email="tony@ballast.dev",
      license="MIT",
      ext_modules=[Extension(
            "detacher", 
            ["src/daemonizer/detach.c", "src/daemonizer/log.c"]
      )],
      package_dir={"": "src/"},
      py_modules=["daemonizer.py"],
      project_urls={"source": "https://gitlab.com/ballast-dev/daemonizer"}
)
