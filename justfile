import 'shared.just'

# _build-<recipe> toolchain path configuration out
_build-gcc toolchain path configuration out:
    test "$3" = release || { echo "unknown configuration: $3" >&2; exit 1; }
    "$1" -std=c17 -O2 -Wall -Wextra -Werror -o "$4/app" "$2"/*.c -lm
    python3 -I scripts/jm.py runjson "$4" "$4/app"

lint: lint-shared
    gcc-14 -std=c17 -Wall -Wextra -Werror -fsyntax-only */*/*.c

test:
    python3 -m unittest discover -s tests
