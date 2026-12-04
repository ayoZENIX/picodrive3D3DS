#include <stdio.h>
#include <string.h>
#include "3ds.h"
#include "3dsconfig.h"

// Fichier de configuration ouvert en lecture ou en écriture.
//
// En écriture, le contenu est d'abord écrit dans "<fichier>.tmp" puis
// renommé à la fermeture : si la console s'éteint ou si la carte SD est
// retirée en pleine écriture, l'ancienne configuration reste intacte au lieu
// de laisser un fichier tronqué.

#define CONFIG_PATH_MAX     1100
#define CONFIG_BUFFER_SIZE  4096

static FILE    *fp = NULL;
static bool    WriteMode = false;
static char    fileBuffer[CONFIG_BUFFER_SIZE];
static size_t  fileBufferLength = 0;
static char    targetPath[CONFIG_PATH_MAX];
static char    tempPath[CONFIG_PATH_MAX + 8];

static void config3dsFlushBuffer()
{
    if (fp && WriteMode && fileBufferLength > 0)
    {
        fwrite(fileBuffer, 1, fileBufferLength, fp);
        fileBufferLength = 0;
        fileBuffer[0] = 0;
    }
}

bool config3dsOpenFile(const char *filename, bool fileWriteMode)
{
    // Ne jamais laisser un fichier précédent ouvert (l'ancienne version ne
    // renvoyait rien dans ce cas).
    if (fp)
    {
        fclose(fp);
        fp = NULL;
    }

    WriteMode = fileWriteMode;
    fileBuffer[0] = 0;
    fileBufferLength = 0;

    if (fileWriteMode)
    {
        snprintf(targetPath, sizeof(targetPath), "%s", filename);
        snprintf(tempPath, sizeof(tempPath), "%s.tmp", targetPath);
        fp = fopen(tempPath, "w");
    }
    else
    {
        targetPath[0] = 0;
        fp = fopen(filename, "r");
    }

    return fp != NULL;
}

void config3dsCloseFile()
{
    if (!fp)
        return;

    if (WriteMode)
    {
        config3dsFlushBuffer();
        bool ok = (fflush(fp) == 0);
        fclose(fp);
        fp = NULL;

        if (ok)
        {
            // Sur la carte SD (FAT), rename() n'écrase pas un fichier existant.
            remove(targetPath);
            if (rename(tempPath, targetPath) != 0)
            {
                // Dernier recours : ne pas perdre les réglages.
                remove(targetPath);
                rename(tempPath, targetPath);
            }
        }
        else
        {
            remove(tempPath);
        }
    }
    else
    {
        fclose(fp);
        fp = NULL;
    }
}

static void config3dsAppendToBuffer(const char *text)
{
    size_t len = strlen(text);

    if (fileBufferLength + len >= CONFIG_BUFFER_SIZE)
        config3dsFlushBuffer();

    if (len >= CONFIG_BUFFER_SIZE)
    {
        // Ligne plus grande que le tampon : écriture directe.
        fwrite(text, 1, len, fp);
        return;
    }

    memcpy(&fileBuffer[fileBufferLength], text, len + 1);
    fileBufferLength += len;
}

void config3dsReadWriteInt32(char *format, int *value, int minValue, int maxValue)
{
    if (!fp)
        return;

    if (WriteMode)
    {
        char tempBuffer[1024] = { 0 };
        if (value != NULL)
        {
            // Écriture : ligne de type "Nom=%d\n"
            snprintf(tempBuffer, 1023, format, *value);
        }
        else
        {
            // Écriture : ligne de commentaire
            snprintf(tempBuffer, 1023, "%s", format);
        }

        config3dsAppendToBuffer(tempBuffer);
    }
    else
    {
        if (value != NULL)
        {
            int readValue = *value;
            if (fscanf(fp, format, &readValue) == 1)
            {
                if (readValue < minValue)
                    readValue = minValue;
                if (readValue > maxValue)
                    readValue = maxValue;
                *value = readValue;
            }
            // Si la ligne est absente (ancien fichier de configuration), la
            // valeur par défaut déjà présente est conservée.
        }
        else
        {
            fscanf(fp, format);
        }
    }
}

void config3dsReadWriteString(char *writeFormat, char *readFormat, char *value)
{
    if (!fp)
        return;

    if (WriteMode)
    {
        char tempBuffer[1024] = { 0 };
        if (value != NULL)
            snprintf(tempBuffer, 1023, writeFormat, value);
        else
            snprintf(tempBuffer, 1023, "%s", writeFormat);

        config3dsAppendToBuffer(tempBuffer);
    }
    else
    {
        if (value != NULL)
        {
            fscanf(fp, readFormat, value);
            char c;
            fscanf(fp, "%c", &c);
        }
        else
        {
            fscanf(fp, readFormat);
            char c;
            fscanf(fp, "%c", &c);
        }
    }
}
