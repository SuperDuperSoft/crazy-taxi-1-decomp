#!/usr/bin/env bash
# Rebuild 1ST_READ.BIN from asm/ and the matching C units in src/, and check it against the original.
# Runs the SDK's Hitachi tools (asmsh, lnk, elf2bin) under wibo, in a Linux container by default.
#   bash build.sh            Kodachi first, SDK fallback (SDK_PATH from .env or the environment)
#   bash build.sh --sdk      use the original compiler for independent verification
#   bash build.sh --kodachi <checkout>   require native C compilation, in build/kodachi/
# SDK_PATH can be any SDK layout: the tools are found by name (asmsh.exe) anywhere under it.
# Docker is the default (any OS). DC_LOCAL=1 is opt-in without Docker: it runs wibo from your PATH (Linux x86_64, or the macOS
# build under Rosetta 2). DC_NATIVE=1 (in .env) is DC_LOCAL=1 with the wibo that
# tools/wibo_native.sh put in build/native (or the folder DC_WIBO names).
set -euo pipefail
cd "$(dirname "$0")"
# shellcheck disable=SC1091
[ -z "${SDK_PATH:-}" ] && [ -f .env ] && . ./.env
[ -n "${SDK_PATH:-}" ] || { echo "[ERROR] no SDK_PATH: put SDK_PATH=\"/path/to/your Katana SDK\" in $PWD/.env (or export it)"; exit 1; }
SDK_PATH="$(cd "$SDK_PATH" && pwd)"
ASMSH="$(find "$SDK_PATH" -iname asmsh.exe -print -quit)"
[ -n "$ASMSH" ] || { echo "[ERROR] no asmsh.exe under $SDK_PATH: not a Katana SDK with the Hitachi tools"; exit 1; }
TOOLS_REL="${ASMSH#"$SDK_PATH"/}"; TOOLS_REL="${TOOLS_REL%/*}"
for t in lnk elf2bin shc; do
  [ -n "$(find "$SDK_PATH/$TOOLS_REL" -maxdepth 1 -iname "$t.exe" -print -quit)" ] || { echo "[ERROR] $t.exe missing next to asmsh.exe in $SDK_PATH/$TOOLS_REL"; exit 1; }
done
R="$PWD"; IMG=1ST_READ.BIN; BASE="$(cat BASE)"; SHCT="Z:\\app\\build\\tmp"
OUT=build; KODACHI_BIN=""
MODE=auto
KODACHI="${KODACHI_PATH:-$HOME/kodachi}"
case "${1:-}" in
  "") [ "$#" = 0 ] || exit 2;;
  --sdk) MODE=sdk; [ "$#" = 1 ] || exit 2;;
  --kodachi)
    [ "$#" = 2 ] || { echo "[ERROR] usage: bash build.sh --kodachi <checkout>"; exit 2; }
    MODE=strict; KODACHI="$2";;
  *) echo "[ERROR] unknown build option: $1"; exit 2;;
esac
if [ "$MODE" != sdk ]; then
  accepted="$(grep -oE '^[0-9a-f]{40}' ../tools/kodachi/revisions.txt || true)"     # the first is the one to install
  pin="$(git -C "$KODACHI" rev-parse --verify HEAD 2>/dev/null || true)"
  reason=""
  if [ "${DC_LOCAL:-0}" != 1 ] && [ "${DC_NATIVE:-0}" != 1 ]; then
    reason="native compilation requires a local Linux or WSL SDK setup"
  elif [ ! -d "$KODACHI" ]; then
    reason="checkout missing at $KODACHI"
  elif [ -z "$pin" ] || ! grep -qxF "$pin" <<< "$accepted"; then
    reason="checkout at $KODACHI must be at ${accepted%%$'\n'*} (tools/kodachi/revisions.txt)"
  elif [ ! -d "$KODACHI/build" ]; then
    reason="compiler binaries missing at $KODACHI/build"
  else
    KODACHI_BIN="$(cd "$KODACHI/build" && pwd -P)"
    OUT=build/kodachi
    echo "C compiler: Kodachi $pin ($KODACHI_BIN)"
  fi
  if [ -n "$reason" ]; then
    [ "$MODE" != strict ] || { echo "[ERROR] Kodachi: $reason" >&2; exit 1; }
    echo "[fallback] Kodachi unavailable: $reason; using the SDK for all C units" >&2
  fi
else
  echo "C compiler: original SDK ($SDK_PATH/$TOOLS_REL)"
fi
OUTW="${OUT//\//\\}"
mkdir -p "$OUT/obj"
# shc's include folders: the unit's own src/, and the source tree's roots where the repo has them (src, modules, events, sdk:
# the headers of C that keeps its original layout)
INC="-include=src"; for d in src modules events sdk/include sdk; do [ -d "$R/$d" ] && [ -n "$(ls "$R/$d"/*/ 2>/dev/null)$(ls "$R/$d"/*.h 2>/dev/null)" ] && INC="$INC,${d//\//\\}"; done
# C units (src/*.c starting with /* @unit <start>-<end> [@data <dstart>-<dend>] [shc options] */)
# replace the asm files in their range(s);
# symbols.txt gives the linker the addresses of globals they use that no file defines.
{
  # align_section: keep the files in input order when their sections differ in alignment (assembly units bring their own)
  printf '%s\n' elf align_section "start P($BASE)" "output $OUTW\\out.elf"
  # units.py emits paths rooted at build. Keep its object ordering in either output folder.
  python3 "$R/tools/1-2-baseline/units.py" objects.txt | while IFS= read -r o; do printf 'input %s%s\n' "$OUTW" "${o:5}"; done
  if [ -n "$(grep -rlE --include="*.c" --include="*.src" "@unit" src 2>/dev/null)" ]; then
    { grep -hoE '[A-Za-z_][A-Za-z0-9_]*' $(grep -rl --include='*.c' '@unit' src 2>/dev/null) /dev/null
      grep -hoE '_[A-Za-z0-9_]+' $(grep -rl --include='*.src' '@unit' src 2>/dev/null) /dev/null | sed 's/^_//'; } | sort -u > "$OUT/c_idents.txt" || true
    if [ -f symbols.txt ]; then awk 'NR==FNR{u[$1]=1; next} !/^#/ && NF==2 && ($2 in u) {printf "define _%s(%s%s)\n", $2, ($1 ~ /^[A-Fa-f]/ ? "0" : ""), $1}' "$OUT/c_idents.txt" symbols.txt; fi
  fi
  printf '%s\n' exit
} > "$OUT/link.sub"
python3 "$R/tools/1-2-baseline/units.py" --units > "$OUT/units.txt"

# The steps, run with $T = the tools folder and the repo as the working directory.
STEPS='
  set -e
  export FILL_IMAGE="$IMG" FILL_BASE="$B"      # the original bytes a unit keeps (+asmfunc) come from this image
  tool() { find "$T" -maxdepth 1 -iname "$1.exe" -print -quit; }
  n=0; i=0; total=$(wc -l < objects.txt | tr -d " ")
  echo "Assembling $total files (first build: a few minutes; later builds: only changed files)"
  while read -r f; do
    i=$((i+1)); [ $((i % 200)) -eq 0 ] && echo "  checked $i/$total, assembled $n"
    o="$OUT/obj/${f%.src}.obj"
    if [ ! -f "$o" ] || [ "asm/$f" -nt "$o" ]; then
      wibo "$(tool asmsh)" "asm\\$f" -object="$OUTW\\obj\\${f%.src}.obj" -cpu=sh4 -endian=little > "$OUT/asm.log" 2>&1 \
        || { cat "$OUT/asm.log"; exit 1; }
      n=$((n+1))
    fi
  done < objects.txt
  echo "assembled $n files"
  # C units: shc (its flags: tools/1-2-baseline/shc_flags.txt, shared with tools/fcmp.py) -> asm, gaps filled with 0xEE and padded to the unit size (tools/1-2-baseline/fill.py), asmsh
  mkdir -p "$OUT/tmp"
  while read -r name start end dstart dend opts; do
    [ -n "$name" ] || continue
    on="${name//\//_}"; sw="${name//\//\\}"      # a unit in a folder of src/: objects named after its path
    o="$OUT/obj/c_$on.obj"
    flags="$(cat "$R/tools/1-2-baseline/shc_flags.txt")"; fillopts=""; shcopts=""; shc="$(tool shc)"; shcw="$TW"; pieces=""; incu=""; release=""; gap=""
    for x in $opts; do case "$x" in
      +*flags) f="${x#+}"; f="$R/tools/1-2-baseline/shc_flags.${f%flags}.txt"       # opt-in (+egflags ...): another set in place of shc_flags.txt
        [ -f "$f" ] || { echo "[ERROR] unit $name: no $f for $x"; exit 1; }
        flags="$(cat "$f")";;
      +r04) [ -n "$R04" ] || { echo "[ERROR] unit $name asks for SHC 5.1r04 (+r04): set SDK_R04_PATH (see README)"; exit 1; }
        shc="$(find "$R04" -maxdepth 1 -iname shc.exe -print -quit)"; shcw="$R04W"; release=r04;;
      +r[0-9][0-9]) v="SDK_R${x#+r}_PATH"; d="${!v:-}"      # another release by its number (+r13, +r11): SDK_R<nn>_PATH in .env, local tools only
        [ -n "$d" ] && shc="$(find "$d" -iname shc.exe -print -quit)" && [ -n "$shc" ] || { echo "[ERROR] unit $name asks for SHC release ${x#+r} ($x): set $v to a folder holding its shc.exe"; exit 1; }
        shcw="${shc%/*}"; shcw="Z:${shcw//\//\\}"; release="${x#+}";;
      +gap=*) gap="${x#+gap=}";;     # -goptimize units: the filler in front of the literal pool (objgap.py)
      +inc=*) incu="$incu ${x#+inc=}";;     # include folders of this unit, searched before the others (repo-relative)
      @ddata=*|@bdata=*) k="${x#@}"; k="${k%%data=*}"; r="${x#*=}"; pieces="$pieces $k"
        fillopts="$fillopts --${k}sec=$OUT/obj/c_${on}_${k}data.s:${r%-*}:${r#*-}";;
      +*) fillopts="$fillopts --${x#+}";;
      *) shcopts="$shcopts $x";; esac; done
    [ -z "$pieces" ] || fillopts="$fillopts --name=$on"
    inc="$INC"; for d in $incu; do inc="-include=${d//\//\\},${inc#-include=}"; done
    case " $opts " in *" +src "*)                 # a part that was assembly in the original: src/<name>.src, straight to asmsh
      if [ ! -f "$o" ] || [ "src/$name.src" -nt "$o" ]; then
        wibo "$(tool asmsh)" "src\\$sw.src" -object="$OUTW\\obj\\c_$on.obj" -cpu=sh4 -endian=little -sjis > "$OUT/asm.log" 2>&1 \
          || { cat "$OUT/asm.log"; exit 1; }
        echo "  assembled unit $name"
      fi
      continue;; esac
    if [ -n "$KODACHI_BIN" ] || [ ! -f "$o" ] || [ "src/$name.c" -nt "$o" ] || [ src -nt "$o" ]; then
      # the options go in a file: SHC 5.0 stops with "Command parameter buffer overflow" on a long command line
      # -goptimize: SHC ignores it with -code=asm, so such a unit is compiled straight to its object and fill.py has no part in it.
      code=asm; ext=s
      case " $opts " in *" -goptimize "*) code=machinecode; ext=obj
        [ -z "$fillopts$pieces" ] && [ "$dstart" = - ] || { echo "[ERROR] unit $name: -goptimize takes no fill options and no data"; exit 1; };;
        *) [ -z "$gap" ] || { echo "[ERROR] unit $name: +gap is for -goptimize units, fill.py fills the others"; exit 1; };; esac
      args=("src\\$sw.c" -code=$code "-object=$OUTW\\obj\\c_$on.$ext" ${flags%%-include=*} $inc $shcopts)
      if [ -z "$release" ] && [[ "$shc" =~ /shc-v5\.[01](r[0-9][0-9])/ ]]; then
        release="${BASH_REMATCH[1]}"
      fi
      compiler="SDK ${release:-$shc}"
      if [ -n "$KODACHI_BIN" ]; then
        native="$KODACHI_BIN/$release/shc"
        reason=""
        if [ -z "$release" ]; then
          reason="cannot identify the SDK release from $shc"
        elif [ ! -x "$native" ]; then
          reason="Kodachi $release executable is missing"
        else
          rm -f "$OUT/obj/c_$on.$ext"
          printf "%s\n" "${args[@]//\\//}" > "$OUT/obj/c_$on.sub"
          if ! env -u SHC_INC -u SHC_LIB SHC_TMP="$PWD/$OUT/tmp" "$native" -subcommand="$OUT/obj/c_$on.sub" > "$OUT/shc.log" 2>&1; then
            reason="Kodachi $release failed"
            cat "$OUT/shc.log" >&2
          elif [ ! -s "$OUT/obj/c_$on.$ext" ]; then
            reason="Kodachi $release did not emit $code"
          fi
        fi
        if [ -z "$reason" ]; then
          compiler="Kodachi $release"
        else
          [ "$MODE" != strict ] || { echo "[ERROR] $name: $reason" >&2; exit 1; }
          echo "[fallback] $name: $reason; using $compiler" >&2
        fi
      fi
      if [ "$compiler" != "Kodachi $release" ]; then
        rm -f "$OUT/obj/c_$on.$ext"
        printf "%s\n" "${args[@]}" > "$OUT/obj/c_$on.sub"
        SHC_LIB="$shcw" SHC_INC="$shcw" SHC_TMP="$SHCT" wibo "$shc" -subcommand="$OUTW\\obj\\c_$on.sub" > "$OUT/shc.log" 2>&1 ||
          { cat "$OUT/shc.log"; exit 1; }
        [ -s "$OUT/obj/c_$on.$ext" ] || { echo "[ERROR] $compiler did not emit $code for $name" >&2; exit 1; }
      fi
      if [ $code = machinecode ]; then
        [ -z "$gap" ] || python3 "$R/tools/1-2-baseline/objgap.py" "$OUT/obj/c_$on.obj" "$gap" || exit 1
        echo "  $compiler compiled $name"
        echo "  compiled C unit $name"
        continue
      fi
      # code at <start>-<end>; with @data, the constant data (C section) as its own piece at <dstart>-<dend>; @ddata/@bdata the D and B sections
      if [ "$dstart" = - ]; then
        python3 "$R/tools/1-2-baseline/fill.py" "$OUT/obj/c_$on.s" "$OUT/obj/c_${on}_f.s" "$start" "$end" $fillopts || exit 1
      else
        python3 "$R/tools/1-2-baseline/fill.py" "$OUT/obj/c_$on.s" "$OUT/obj/c_${on}_f.s" "$start" "$end" \
          "$OUT/obj/c_${on}_data.s" "$dstart" "$dend" "$on" $fillopts || exit 1
        pieces="$pieces _"
      fi
      for k in $pieces; do
        p="c_${on}_${k#_}data"; [ "$k" = _ ] && p="c_${on}_data"
        wibo "$(tool asmsh)" "$OUTW\\obj\\$p.s" -object="$OUTW\\obj\\$p.obj" -cpu=sh4 -endian=little > "$OUT/asm.log" 2>&1 \
          || { cat "$OUT/asm.log"; exit 1; }
      done
      wibo "$(tool asmsh)" "$OUTW\\obj\\c_${on}_f.s" -object="$OUTW\\obj\\c_$on.obj" -cpu=sh4 -endian=little > "$OUT/asm.log" 2>&1 \
        || { cat "$OUT/asm.log"; exit 1; }
      echo "  $compiler compiled $name"
      echo "  compiled C unit $name"
    fi
  done < "$OUT/units.txt"
  echo "linking"
  wibo "$(tool lnk)" -subcommand="$OUTW\\link.sub" > "$OUT/link.log" 2>&1 || { tr -d "\r" < "$OUT/link.log" | grep -v "^: input" | tail -20; exit 1; }
  # lnk exits 0 with an unresolved symbol (it is only a warning): the call would go to address 0.
  if grep -qi "UNDEFINED" "$OUT/link.log"; then tr -d "\r" < "$OUT/link.log" | grep -i "UNDEFINED"; exit 1; fi
  rm -f "$OUT/out.bin"
  wibo "$(tool elf2bin)" -s "$B" "$OUTW\\out.elf" > "$OUT/elf2bin.log" 2>&1 || { cat "$OUT/elf2bin.log"; exit 1; }
'
if [ "${DC_NATIVE:-0}" = 1 ]; then
  DC_LOCAL=1; W="${DC_WIBO:-build/native}"
  [ -x "$W/wibo" ] && PATH="$(cd "$W" && pwd):$PATH"
fi
if [ "${DC_LOCAL:-0}" = 1 ]; then
  command -v wibo >/dev/null || { echo "[ERROR] DC_LOCAL=1 needs wibo on PATH (github.com/decompals/wibo; on macOS: bash tools/wibo_native.sh)"; exit 1; }
  TW="Z:$(printf '%s' "$SDK_PATH/$TOOLS_REL" | tr / '\\')"     # wibo maps Z:\ to /
  SHCT="$OUTW\\tmp"     # Z:\app is the container's mount: here the repo's own build/tmp
  for v in ${!SDK_R@}; do export "$v"; done      # SDK_R<nn>_PATH: the releases units ask for (+r13 ...)
  R04="${SDK_R04_PATH:-}"; R04W=""; [ -n "$R04" ] && R04W="Z:$(printf '%s' "$R04" | tr / '\\')"
  if ! T="$SDK_PATH/$TOOLS_REL" TW="$TW" B="$BASE" IMG="$IMG" R="$R" SHCT="$SHCT" INC="$INC" R04="$R04" R04W="$R04W" OUT="$OUT" OUTW="$OUTW" KODACHI_BIN="$KODACHI_BIN" MODE="$MODE" bash -c "$STEPS" </dev/null; then
    [ "$MODE" = auto ] && [ -n "$KODACHI_BIN" ] || exit 1
    echo "[fallback] Kodachi build failed; rebuilding with the original SDK" >&2
    exec bash "$R/build.sh" --sdk
  fi
else
  . "$R/tools/docker_check.sh"
  docker_ready "$R/tools/tools-image" || exit 1      # builds the dc-tools image (wibo) on first use
  IMAGE="${DC_TOOLS_IMAGE:-dc-tools}"
  TW="Z:$(printf '%s' "/sdk/$TOOLS_REL" | tr / '\\')"
  docker run --rm -v "$SDK_PATH":/sdk:ro -v "$R":/app -w /app -e T="/sdk/$TOOLS_REL" -e TW="$TW" -e B="$BASE" -e R=/app -e SHCT="$SHCT" -e IMG="$IMG" -e INC="$INC" -e OUT="$OUT" -e OUTW="$OUTW" \
    ${SDK_R04_PATH:+-v "$SDK_R04_PATH":/r04:ro -e R04=/r04 -e R04W='Z:\\r04'} "$IMAGE" bash -c "$STEPS" </dev/null
fi
if cmp -s "$OUT/out.bin" "$IMG"; then
  if [ "$MODE" = auto ] && [ -n "$KODACHI_BIN" ]; then
    cp "$OUT/out.bin" "$OUT/publish.bin"
    mv -f "$OUT/publish.bin" build/out.bin
  fi
  echo "MATCH: $OUT/out.bin is byte-identical to $IMG"
else
  echo "DIFFERS: $OUT/out.bin vs $IMG (expected if you changed the game; a failure if you did not)"
  cmp "$OUT/out.bin" "$IMG" | head -1 || true
  if [ "$MODE" = auto ] && [ -n "$KODACHI_BIN" ]; then
    echo "[fallback] Kodachi build differs from retail; rebuilding with the original SDK" >&2
    exec bash "$R/build.sh" --sdk
  fi
  [ -z "$KODACHI_BIN" ] && [ "${DC_EXPECT_CHANGES:-0}" = 1 ] || exit 1
fi
