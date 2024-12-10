#include <stdio.h>
#include "listpengguna.h"

void CreateListPengguna(ListPengguna *l)
{
    int i;
    for (i = IDX_MIN_STATIK; i < CAPACITY_STATIK; i++)
    {
        l->contents[i].id = MARK_STATIK;
    }
}

int ListPenggunaLength(ListPengguna l)
{
    int i = IDX_MIN_STATIK;
    while (i < CAPACITY_STATIK && l.contents[i].id != MARK_STATIK)
    {
        i++;
    }
    return i;
}

IdxType getFirstIdxListPengguna(ListPengguna l)
{
    return IDX_MIN_STATIK;
}

IdxType getLastIdxListPengguna(ListPengguna l)
{
    return ListPenggunaLength(l) - 1;
}

boolean isIdxValidListPengguna(ListPengguna l, IdxType i)
{
    return i >= IDX_MIN_STATIK && i < CAPACITY_STATIK;
}

boolean isIdxEffListPengguna(ListPengguna l, IdxType i)
{
    return i >= IDX_MIN_STATIK && i < ListPenggunaLength(l) - 1;
}

boolean isEmptyListPengguna(ListPengguna l)
{
    return ListPenggunaLength(l) == 0;
}

boolean isFullListPengguna(ListPengguna l)
{
    return ListPenggunaLength(l) == CAPACITY_STATIK;
}

int indexOfListPengguna(ListPengguna l, User val)
{
    for (int i = IDX_MIN_STATIK; i < CAPACITY_STATIK; i++)
    {
        if (l.contents[i].id == val.id)
        {
            return i;
        }
    }
    return IDX_UNDEF_STATIK;
}

void insertFirstListPengguna(ListPengguna *l, User val)
{
    if (isFullListPengguna(*l))
    {
        return;
    }
    for (int i = getLastIdxListPengguna(*l); i >= IDX_MIN_STATIK; i--)
    {
        l->contents[i + 1] = l->contents[i];
    }
    l->contents[IDX_MIN_STATIK] = val;
}

void insertAtListPengguna(ListPengguna *l, User val, IdxType idx)
{
    if (isFullListPengguna(*l) || !isIdxValidListPengguna(*l, idx))
    {
        return;
    }
    for (int i = getLastIdxListPengguna(*l); i >= idx; i--)
    {
        l->contents[i + 1] = l->contents[i];
    }
    l->contents[idx] = val;
}

void insertLastListPengguna(ListPengguna *l, User val)
{
    if (isFullListPengguna(*l))
    {
        return;
    }
    l->contents[getLastIdxListPengguna(*l) + 1] = val;
}

void deleteFirstListPengguna(ListPengguna *l, User *val)
{
    if (isEmptyListPengguna(*l))
    {
        return;
    }
    *val = l->contents[IDX_MIN_STATIK];
    for (int i = IDX_MIN_STATIK; i < getLastIdxListPengguna(*l); i++)
    {
        l->contents[i] = l->contents[i + 1];
    }
    l->contents[getLastIdxListPengguna(*l)].id = MARK_STATIK;
}

void deleteAtListPengguna(ListPengguna *l, User *val, IdxType idx)
{
    if (isEmptyListPengguna(*l) || !isIdxEffListPengguna(*l, idx))
    {
        return;
    }
    *val = l->contents[idx];
    for (int i = idx; i < getLastIdxListPengguna(*l); i++)
    {
        l->contents[i] = l->contents[i + 1];
    }
    l->contents[getLastIdxListPengguna(*l)].id = MARK_STATIK;
}

void deleteLastListPengguna(ListPengguna *l, User *val)
{
    if (isEmptyListPengguna(*l))
    {
        return;
    }
    *val = l->contents[getLastIdxListPengguna(*l)];
    l->contents[getLastIdxListPengguna(*l)].id = MARK_STATIK;
}

boolean isUserAlreadyExist(ListPengguna l, Word username)
{
    for (int i = IDX_MIN_STATIK; i < CAPACITY_STATIK; i++)
    {
        if (wordStringCompare(username, l.contents[i].email))
        {
            return true;
        }
    }
    return false;
}

void findEmailID(Word emailInput, ListPengguna *l, int *userID, boolean *emailExist)
{
    *emailExist = false;
    *userID = IDX_UNDEF_STATIK;
    for (int i = IDX_MIN_STATIK; i < ListPenggunaLength(*l); i++)
    {
        if (wordStringCompare(emailInput, l->contents[i].email))
        {
            *emailExist = true;
            *userID = l->contents[i].id;
            return;
        }
    }
}

boolean passwordChecker(int userID, ListPengguna l, Word passwordInput)
{
    return wordStringCompare(passwordInput, l.contents[userID].password);
}

boolean isValidEmailLength(char *email)
{
    return stringLength(email) < MAX_EMAIL_LENGTH;
}

boolean isValidPasswordLength(char *password)
{
    return stringLength(password) < MAX_PASSWORD_LENGTH;
}

boolean isValidEmailFormat(char *email)
{
    int i = 0;
    int state = 0; // 0: local-part, 1: domain, 2: after dot (TLD[top level domain])
    int len = 0;
    int TLDLen = 0;

    // mengecek apakah karakter pertama valid
    if (!((email[0] >= 'a' && email[0] <= 'z') ||
          (email[0] >= 'A' && email[0] <= 'Z') ||
          (email[0] >= '0' && email[0] <= '9') ||
          email[0] == '.' || email[0] == '_' ||
          email[0] == '%' || email[0] == '+' ||
          email[0] == '-'))
    {
        return false; // karakter tidak sesuai regex
    }

    while (email[i] != '\0')
    {
        switch (state)
        {
        case 0: // validasi bagian local
            if (email[i] == '@')
            {
                if (len == 0)
                    return false; // error karena bagian local kosong
                state = 1;        // Langsung ke state domain
                len = 0;
            }
            else if ((email[i] >= 'a' && email[i] <= 'z') ||
                     (email[i] >= 'A' && email[i] <= 'Z') ||
                     (email[i] >= '0' && email[i] <= '9') ||
                     email[i] == '.' || email[i] == '_' ||
                     email[i] == '%' || email[i] == '+' ||
                     email[i] == '-')
            {
                len++;
            }
            else
            {
                return false; // karakter tidak sesuai regex
            }
            break;

        case 1: // validasi bagian domain
            if (email[i] == '.')
            {
                if (len == 0)
                    return false; // bagian domain kosong
                if (email[i - 1] == '-')
                    return false; // domain tidak boleh diakhiri dengan hyphen
                state = 2;
                len = 0;
            }
            else if ((email[i] >= 'a' && email[i] <= 'z') ||
                     (email[i] >= 'A' && email[i] <= 'Z') ||
                     (email[i] >= '0' && email[i] <= '9') ||
                     email[i] == '-')
            {
                len++;
            }
            else
            {
                return false; // karakter tidak sesuai regex
            }
            break;

        case 2: // Validasi TLD
            if ((email[i] >= 'a' && email[i] <= 'z') ||
                (email[i] >= 'A' && email[i] <= 'Z'))
            {
                TLDLen++;
            }
            else
            {
                return false;
            }
            break;
        }
        i++;
    }

    // pengecekan akhir
    if (state != 2)
        return false; // Must have @domain.tld
    if (TLDLen < 2)
        return false; // TLD setidaknya memiliki 2 huruf

    return true;
}

void intToUserID(int id, char *userID)
{
    sprintf(userID, "USER%03d", id);
}

int emailToId(ListPengguna l, char *email)
{
    for (int i = 0; i < ListPenggunaLength(l); i++)
    {
        if (stringStringCompare(l.contents[i].email, email))
        {
            return l.contents[i].id;
        }
    }
    return EMAIL_MARK;
}

void idToEmail(ListPengguna l, int id, char *email)
{
    for (int i = 0; i < ListPenggunaLength(l); i++)
    {
        if (l.contents[i].id == id)
        {
            stringCopy(email, l.contents[i].email);
            return;
        }
    }
    email[0] = '\0'; // Email kosong jika ID tidak ditemukan
}

void getUserEmail(ListPengguna l, int userId, char *email)
{
    for (int i = 0; i < CAPACITY_STATIK; i++)
    {
        if (l.contents[i].id == userId)
        {
            stringCopy(email, l.contents[i].email);
            return;
        }
    }
    stringCopy(email, "unknown@email.com"); // Default jika tidak ditemukan
}