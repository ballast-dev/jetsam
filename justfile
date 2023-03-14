TLD := `git rev-parse --show-toplevel`

# setup environment 
env:
    @python3 -m venv .venv/
    @source ./venv/bin/activate

# build the module
build:
    # looks for setup.py in the current directory
    @pip install -e {{TLD}}
