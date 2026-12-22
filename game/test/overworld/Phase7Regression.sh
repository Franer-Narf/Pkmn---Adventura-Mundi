#!/usr/bin/env bash
# Run from game/ with an activated native mGBA toolchain.
set -euo pipefail

if (( $# != 4 )); then
    echo "Usage: $0 immutable-bundle own-6.9.sav own-7.7.sav work-directory" >&2
    exit 2
fi
bundle=$1
legacy69=$2
legacy77=$3
work=$4
rom="$bundle/adventuramundi.gba"
lua=test/overworld/lua
mkdir -p "$work"

run() {
    local name=$1 suite=$2 save=$3
    shift 3
    local log="$work/$name.log"
    if ! python3 test/overworld/NativeRunner.py run "$lua/$suite.lua" "$rom" "$save" \
        --bundle "$bundle" --out "$work/runs" --timeout 240 --case-name "$name" "$@" >"$log"; then
        tail -n 40 "$log" >&2
        return 1
    fi
    tail -n 2 "$log"
}

extract() {
    local case
    case=$(sed -n 's/^case-dir: //p' "$work/$1.log")
    dd if="$case/emulator/Verify1.sav" of="$work/$1.raw.sav" bs=131072 count=1 status=none
}

run upgrade77 PrivateGardenCrops "$legacy77" --env PW_GARDEN_CROPS_CASE=phase7-upgrade-77
run arrival PrivateIsland "$legacy69" --env PW_ISLAND_CASE=phase7-arrival
extract arrival
run nursery DaycareFullWithdraw "$work/arrival.raw.sav" --env PW_DCFULL_RELEASE=1 \
    --env PW_DCFULL_LIFECYCLE=1 --env PW_DCFULL_PHASE7=1
extract nursery
run growth PrivateGardenCrops "$work/nursery.raw.sav" --env PW_GARDEN_CROPS_CASE=phase7-growth
extract growth
run residents PrivateGardenParty "$work/growth.raw.sav" --env PW_GARDEN_PARTY_CASE=phase7
extract residents
run console PrivateChaletStats "$work/residents.raw.sav" --env PW_CHALET_STATS_CASE=phase7
extract console
run reward VsSeekerRematch "$work/console.raw.sav" --env PW_PHASE7_CHAIN=1 \
    --env PW_SEEKER_CASE=ordinary --env PW_TRAINER_REWARD=enabled
extract reward
run travel PrivateGardenCrops "$work/reward.raw.sav" --env PW_PHASE7_CHAIN=1 \
    --env PW_GARDEN_CROPS_CASE=travel --env PW_GARDEN_TRAVEL_PARTY=1 \
    --env PW_GARDEN_TRAVEL_BANK=1 --env PW_GARDEN_TRAVEL_DAYCARE=1
extract travel
run collect DaycareFullPartyEgg "$work/travel.raw.sav" --env PW_PHASE7_CHAIN=1 --env PW_DAYCARE_PENDING_SAVE=1
extract collect
python3 test/overworld/VerifyPhase7Save.py "$work/collect.raw.sav" "$work/recover.raw.sav" \
    "$work/oracle.txt" | tee "$work/generations.log"
run recovery Phase7Recovery "$work/recover.raw.sav" --env "PW_PHASE7_ORACLE=$(<"$work/oracle.txt")"
run hatch AdventuraEggHatch "$work/collect.raw.sav" --env PW_EGG_FROM_DAYCARE=1
