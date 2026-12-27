[![Build](https://github.com/marsp0/vl-browser/actions/workflows/main.yml/badge.svg)](https://github.com/marsp0/vl-browser/actions/workflows/main.yml)
[![Static Badge](https://img.shields.io/badge/gcovr-coverage-blue)](https://marsp0.github.io/vl-browser/index.html)

# VL Browser
Browser with minimal set of dependencies and no bloat.

Overall goals for this project:
- [ ] [HTML5](https://html.spec.whatwg.org/multipage/)
- [ ] [CSS](https://drafts.csswg.org/css-syntax-3)
- [ ] [ECMA2024](https://262.ecma-international.org/) compliant javascript engine
- [ ] Minimal bloat - Different people understand different things by "bloat". I don't have it clearly defined yet, but I can give you an example of what I do not want. Installing firefox on minimal debian 12 install with Xorg requires approx. 230MB. Not sure where it is all coming from but it is too much.

# Build

```
# install required libs
apt-get install -y libegl1 libgl-dev libegl-dev

# build folder
make -p ./out

# compile tests
make tvl

# compile browser
make vl
```

## Thanks

- [html5lib-tests](https://github.com/html5lib/html5lib-tests)
- [css-tokenizer-tests](https://github.com/romainmenke/css-tokenizer-tests)
- [parse-css](https://github.com/tabatkins/parse-css)


## Useful links

- [How browsers Work](https://taligarsiel.com/projects/howbrowserswork1.html) by Tali Garsiel