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

with open("README.md", "r") as f:
      long_desc = f.read()

setup(name="daemonizer",
      version="0.1.6",
      description="Takes a function and daemonizes it",
      long_description=long_desc,
      long_description_content_type="text/markdown",
      author="Tony B",
      author_email="tony@ballast.dev",
      license="MIT",
      license_files=["LICENSE"],
      ext_modules=[Extension(
            name="detacher", 
            sources=["src/daemonizer/detach.c",
                     "src/daemonizer/log.c"],
            include_dirs=["src/daemonizer/"]
      )],
      package_dir={"": "src/"},
      py_modules=["daemonizer.py"],
      project_urls={"source": "https://gitlab.com/ballast-dev/daemonizer"},
      python_requires=">=3.8",
)
