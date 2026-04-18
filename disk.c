#include <stdio.h>
#include <sys/statvfs.h>

int main() {
    struct statvfs info;

    // Analyse du disque racine "/"
    if (statvfs("/", &info) != 0) {
        perror("Erreur lors de la récupération des informations du disque");
        return 1;
    }

    // Calcul des valeurs en octets
    unsigned long long total = (unsigned long long)info.f_blocks * info.f_frsize;
    unsigned long long libre = (unsigned long long)info.f_bfree * info.f_frsize;
    unsigned long long disponible = (unsigned long long)info.f_bavail * info.f_frsize;
    unsigned long long utilise = total - libre;

    // Conversion en Go pour plus de lisibilité
    double total_gb = total / (1024.0 * 1024.0 * 1024.0);
    double libre_gb = libre / (1024.0 * 1024.0 * 1024.0);
    double dispo_gb = disponible / (1024.0 * 1024.0 * 1024.0);
    double utilise_gb = utilise / (1024.0 * 1024.0 * 1024.0);

    printf("=== Espace disque sur / ===\n\n");
    printf("Total          : %.2f GB\n", total_gb);
    printf("Utilisé        : %.2f GB\n", utilise_gb);
    printf("Libre (total)  : %.2f GB\n", libre_gb);
    printf("Disponible     : %.2f GB\n", dispo_gb);
    printf("Pourcentage utilisé : %.1f%%\n", (utilise * 100.0) / total);

    return 0;
}
