/* ================================================================
 * post_processing.h - Hau xu ly ket qua AI
 *
 * Cac van de neu chi dung raw AI output:
 *   1. Flickering: AI doi qua lai giua SAFE va WARNING theo tung frame
 *   2. False Positive: 1 mau cao dot xuat lam bao dong nham
 *   3. Latency: He thong muon truoc khi xac nhan trang thai on dinh
 *
 * Giai phap:
 *   - Majority Voting: lay ket qua pho bien nhat trong N frame gan nhat
 *   - Debounce Counter: phai co K lan lien tiep moi chuyen trang thai
 *   - Cooldown Timer: sau khi thoat DANGER, khoa WARNING mot thoi gian
 * ================================================================ */

#ifndef POST_PROCESSING_H
#define POST_PROCESSING_H

#include <stdint.h>
#include "../Inference/ai_engine.h"

/* ---------------------------------------------------------------
 * MAJORITY VOTING
 * Lay ket qua xuat hien nhieu nhat trong cua so N frame
 * --------------------------------------------------------------- */
#define VOTING_WINDOW   5U      /* Xet 5 frame gan nhat */

typedef struct {
    Fire_Status_t window[VOTING_WINDOW];
    uint8_t       head;
    uint8_t       count;
} MajorityVoter_t;

void          MajVote_Init(MajorityVoter_t *mv);
void          MajVote_Push(MajorityVoter_t *mv, Fire_Status_t label);
Fire_Status_t MajVote_Result(const MajorityVoter_t *mv);

/* ---------------------------------------------------------------
 * DEBOUNCE FILTER
 * Chi chuyen sang trang thai moi khi du K lan lien tiep
 * Ngan chuyen trang thai qua nhanh (Flickering)
 * --------------------------------------------------------------- */
#define DEBOUNCE_COUNT_RISE  3U    /* Can 3 lan lien tiep de leo thang */
#define DEBOUNCE_COUNT_FALL  5U    /* Can 5 lan lien tiep de ha cap    */

typedef struct {
    Fire_Status_t confirmed;    /* Trang thai da duoc xac nhan */
    Fire_Status_t candidate;    /* Trang thai dang xem xet */
    uint8_t       counter;
} Debounce_t;

void          Debounce_Init(Debounce_t *db);
Fire_Status_t Debounce_Update(Debounce_t *db, Fire_Status_t raw);

/* ---------------------------------------------------------------
 * COOLDOWN TIMER
 * Sau khi thoat DANGER, giu trang thai WARNING it nhat N chu ky
 * Tranh he thong bao "an toan" qua som khi khoi/nhiet chua giam han
 * --------------------------------------------------------------- */
#define COOLDOWN_CYCLES  10U    /* So chu ky can giu trang thai cao hon */

typedef struct {
    uint8_t     cooldown_remaining;
    uint8_t     enabled;
} CooldownTimer_t;

void          Cooldown_Init(CooldownTimer_t *cd);
Fire_Status_t Cooldown_Apply(CooldownTimer_t *cd, Fire_Status_t status);

#endif /* POST_PROCESSING_H */
