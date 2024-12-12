/* File : notifikasi.h */

#ifndef NOTIFIKASI_H
#define NOTIFIKASI_H

#include "../../modules/boolean.h"
#include "../../modules/ADT/types.h"

/* Konfigurasi Program */
#define MIN_INTERACTION_THRESHOLD 5

/* Selektor Notification */
#define NOTIF_TIME(n) ((n).time)
#define NOTIF_IMPORTANCE(n) ((n).importance)
#define NOTIF_SUBJECT(n) ((n).subject)

/* Definisi Notifikasi sebagai Priority Queue */

typedef PrioQueue Notifikasi;

/* Kreator Notifikasi */
void CreateNotifikasi(Notifikasi *notif);

/* Prototipe Operasi Notifikasi */
boolean isNotifikasiEmpty(Notifikasi notif);
boolean isNotifikasiFull(Notifikasi notif);
int lengthNotifikasi(Notifikasi notif);
void enqueueNotifikasi(Notifikasi *notif, Notification val);
void dequeueNotifikasi(Notifikasi *notif, Notification *val);
void displayNotifikasi(Notifikasi notif);

#endif /* NOTIFIKASI_H */