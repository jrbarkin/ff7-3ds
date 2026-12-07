# Build environment for FF7-3DS: the pinned devkitARM image (the digest tools/dkp used before this file existed),
# plus the two tools `make cia` needs: makerom (built from a pinned Project_CTR commit) and bannertool (a
# sha256-verified release), and Pillow for tools/make_banner.py. The approach follows maurizi/ff9-3ds
# (GPL-3.0), see docs/provenance.md.
#
# Build and run it through tools/dkp, which tags the image with this file's hash and builds it once.
FROM docker.io/devkitpro/devkitarm@sha256:15b79ce75822c289538d8153da5fa7aafe5e6adc32ad8a575a197beca0f0761b

RUN apt-get update \
    && apt-get install -y --no-install-recommends python3 python3-pil make git curl unzip ca-certificates g++ \
    && rm -rf /var/lib/apt/lists/*

# makerom 0.19.0 from source at a pinned commit (the tag makerom-v0.19.0), bannertool 1.2.2 from its release.
RUN set -e; cd /tmp; \
    git clone -q --depth 1 --branch makerom-v0.19.0 https://github.com/3DSGuy/Project_CTR.git; \
    test "$(git -C Project_CTR rev-parse HEAD)" = e8f5f529c54ff9b22a2491a480ffa69206bf7b19; \
    make -C Project_CTR/makerom deps >/dev/null; make -C Project_CTR/makerom >/dev/null; \
    curl -fsSL -o bannertool.zip https://github.com/Epicpkmn11/bannertool/releases/download/v1.2.2/bannertool.zip; \
    echo "e4259c08fe8944ebadd5f4b96f9a8603e5427338074cfc46323fbbc3410d51ed  bannertool.zip" | sha256sum -c; \
    unzip -q bannertool.zip -d bannertool; \
    install -m 755 Project_CTR/makerom/bin/makerom bannertool/linux-x86_64/bannertool /usr/local/bin/; \
    rm -rf Project_CTR bannertool bannertool.zip
