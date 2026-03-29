#include "post_processing.h"
#include <string.h>

/* ================================================================
 * MAJORITY VOTING
 * ================================================================ */
void MajVote_Init(MajorityVoter_t *mv) {
    memset(mv, 0, sizeof(MajorityVoter_t));
}

void MajVote_Push(MajorityVoter_t *mv, Fire_Status_t label) {
    mv->window[mv->head] = label;
    mv->head = (mv->head + 1U) % VOTING_WINDOW;
    if (mv->count < VOTING_WINDOW) mv->count++;
}

Fire_Status_t MajVote_Result(const MajorityVoter_t *mv) {
    if (mv->count == 0U) return FIRE_SAFE;

    /* Dem so lan xuat hien cua tung nhan */
    uint8_t votes[3] = {0, 0, 0};
    for (uint8_t i = 0; i < mv->count; i++) {
        votes[(uint8_t)mv->window[i]]++;
    }

    /* Tim nhan co so phieu cao nhat */
    Fire_Status_t best = FIRE_SAFE;
    for (uint8_t cls = 1; cls < 3U; cls++) {
        if (votes[cls] > votes[(uint8_t)best]) {
            best = (Fire_Status_t)cls;
        }
    }
    return best;
}

/* ================================================================
 * DEBOUNCE FILTER
 * Chi doi sang candidate neu du lan lien tiep
 * ================================================================ */
void Debounce_Init(Debounce_t *db) {
    db->confirmed = FIRE_SAFE;
    db->candidate = FIRE_SAFE;
    db->counter   = 0U;
}

Fire_Status_t Debounce_Update(Debounce_t *db, Fire_Status_t raw) {
    if (raw == db->candidate) {
        db->counter++;

        /* Nguong chuyen trang thai khac nhau cho leo thang va ha cap */
        uint8_t required = (raw > db->confirmed)
                           ? DEBOUNCE_COUNT_RISE   /* Leo thang: can it hon */
                           : DEBOUNCE_COUNT_FALL;  /* Ha cap:   can nhieu hon */

        if (db->counter >= required) {
            db->confirmed = raw;
            db->counter   = 0U;
        }
    } else {
        /* Trang thai thay doi -> reset bo dem, bat dau tinh lai */
        db->candidate = raw;
        db->counter   = 1U;
    }

    return db->confirmed;
}

/* ================================================================
 * COOLDOWN TIMER
 * Sau khi thoat DANGER, van giu WARNING them N chu ky
 * ================================================================ */
void Cooldown_Init(CooldownTimer_t *cd) {
    cd->cooldown_remaining = 0U;
    cd->enabled            = 1U;
}

Fire_Status_t Cooldown_Apply(CooldownTimer_t *cd, Fire_Status_t status) {
    if (!cd->enabled) return status;

    if (status == FIRE_DANGER) {
        /* Dang o trang thai nguy hiem -> nap day Cooldown */
        cd->cooldown_remaining = COOLDOWN_CYCLES;
        return FIRE_DANGER;
    }

    if (cd->cooldown_remaining > 0U) {
        cd->cooldown_remaining--;
        /* Neu AI bao SAFE nhung van con cooldown -> ha xuong WARNING */
        if (status < FIRE_WARNING) {
            return FIRE_WARNING;
        }
    }

    return status;
}
