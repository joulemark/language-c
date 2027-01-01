import 'shared.just'

# _build-<recipe> toolchain path configuration out
_build-gcc toolchain path configuration out:
    make -C "$2" CC="$1" CONFIG="$3" OUT="$4"
    python3 -I scripts/jm.py runjson "$4" "$4/app"

lint: lint-shared
    gcc-14 -std=c17 -Wall -Wextra -Werror -fsyntax-only */*/*.c

test:
    python3 -m unittest discover -s tests
