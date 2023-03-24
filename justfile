TLD := `git rev-parse --show-toplevel`

# setup environment 
env:
    @python3 -m venv .venv/
    @source ./venv/bin/activate

# build the module
build:
    # looks for setup.py in the current directory
    @pip install -e {{TLD}}


test-publish:
    rm -rf build dist
    python -m build -s  
    twine upload -r testpypi dist/*


publish:
    rm -rf build dist
    python -m build -s  
    twine upload dist/*

