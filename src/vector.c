#include "Vector/vector.h"

int VectorNew(Vector *v, size_t item_size)
{
    if (v == NULL || item_size == 0)
    {
        return 1;
    }
    v->item_size = item_size;
    v->count = 0;
    v->capacity = 2;
    if (v->capacity > (size_t)-1 / v->item_size)
    {
        return 1;
    }
    if ((v->data = malloc(v->capacity * v->item_size)) == NULL)
    {
        v->item_size = 0;
        v->capacity = 0;
        return 1;
    }
    return 0;
}

int VectorAdd(Vector *v, const void *item)
{
    if (v == NULL || v->data == NULL || v->item_size == 0)
    {
        return 1;
    }
    if (v->count == v->capacity)
    {
        unsigned char *tmp;
        if (v->capacity > (size_t)-1 / 2)
        {
            return 1;
        }
        size_t nc = v->capacity << 1;
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    memcpy(v->data + (v->count * v->item_size), item, v->item_size);
    if (v->count == (size_t)-1)
    {
        return 1;
    }
    v->count++;
    return 0;
}

int VectorRemoveAt(Vector *v, size_t index)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (index >= v->count)
    {
        return 1;
    }
    unsigned char *target_addr = v->data + (v->item_size * index);
    memmove(target_addr, target_addr + v->item_size, v->item_size * ((v->count - (index + 1))));
    v->count--;
    return 0;
}

void _VectorRemoveAt(Vector *v, size_t index)
{
    unsigned char *target_addr = v->data + (v->item_size * index);
    memmove(target_addr, target_addr + v->item_size, v->item_size * ((v->count - (index + 1))));
    v->count--;
}

int __VectorRemove(Vector *v, const void *value)
{
    unsigned char *dest;
    for (size_t i = 0; i < v->count; i++)
    {
        dest = v->data + (v->item_size * i);
        if (!memcmp(dest, value, v->item_size))
        {
            memmove(dest, dest + v->item_size, v->item_size * (v->count - (i + 1)));
            v->count--;
            return 0;
        }
    }
    return 1;
}

int __VectorRemoveStr(Vector *v, const char *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!strcmp(*(char **)target_addr, value))
        {
            memmove(target_addr, target_addr + v->item_size, v->item_size * (v->count - (i + 1)));
            v->count--;
            return 0;
        }
    }
    return 1;
}

int VectorRemoveRange(Vector *v, size_t a, size_t b)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (a >= b || b > v->count)
    {
        return 1;
    }
    memmove(v->data + (v->item_size * a), v->data + (v->item_size * b), v->item_size * (v->count - b));
    
    v->count -= b - a;
    return 0;
}

void _VectorRemoveRange(Vector *v, size_t a, size_t b)
{
    memmove(v->data + (v->item_size * a), v->data + (v->item_size * b), v->item_size * (v->count - b));
    v->count -= b - a;
}

int __VectorContains(Vector *v, const void *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!memcmp(target_addr, value, v->item_size))
        {
            return 0;
        }
    }
    return 1;
}

int __VectorContainsStr(Vector *v, const char *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!strcmp(*(char **)target_addr, value))
        {
            return 0;
        }
    }
    return 1;
}

int VectorInsert(Vector *v, size_t index, const void *value)
{
    if (v == NULL || v->data == NULL || v->item_size == 0)
    {
        return 1;
    }
    if (index > v->count || v->count == (size_t)-1)
    {
        return 1;
    }
    if ((v->count + 1) >= v->capacity)
    {
        unsigned char *tmp;
        if (v->capacity > (size_t)-1 / 2)
        {
            return 1;
        }
        size_t nc = v->capacity << 1;
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *target_addr = v->data + (v->item_size * (index + 1));
    unsigned char *src_addr = v->data + (v->item_size * index);
    memmove(target_addr, src_addr, v->item_size * (v->count - index));
    memcpy(src_addr, value, v->item_size);

    if (v->count == (size_t)-1)
    {
        return 1;
    }
    v->count++;
    return 0;    
}

int _VectorInsert(Vector *v, size_t index, const void *value)
{
    if ((v->count + 1) >= v->capacity)
    {
        unsigned char *tmp;
        size_t nc = v->capacity << 1;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *target_addr = v->data + (v->item_size * (index + 1));
    unsigned char *src_addr = v->data + (v->item_size * index);
    memmove(target_addr, src_addr, v->item_size * (v->count - index));
    memcpy(src_addr, value, v->item_size);

    v->count++;
    return 0;    
}

int VectorInsertVector(Vector *v, Vector *src, size_t index)
{
    if (v == NULL || src == NULL || v->data == NULL || src->data == NULL)
    {
        return 1;
    }
    if (index > v->count || v->count > (size_t)-1 - src->count) // TODO: Check if src and v have the same item_size
    {
        return 1;
    }
    size_t x = v->count + src->count;
    if (x >= v->capacity)
    {
        size_t nc = v->capacity;
        while (nc < x)
        {
            if (nc > (size_t)-1 / 2)
            {
                return 1;
            }
            nc <<= 1;
        }
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *s = v->data + (v->item_size * index);

    memmove(s + (v->item_size * src->count), s, v->item_size * (v->count - index));
    memcpy(s, src->data, v->item_size * src->count);
    v->count = x;
    return 0;
}

int _VectorInsertVector(Vector *v, Vector *src, size_t index)
{
    size_t x = v->count + src->count;
    if (x >= v->capacity)
    {
        size_t nc = v->capacity;
        while (nc < x)
        {
            nc <<= 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *s = v->data + (v->item_size * index);

    memmove(s + (v->item_size * src->count), s, v->item_size * (v->count - index));
    memcpy(s, src->data, v->item_size * src->count);
    v->count = x;
    return 0;
}

int VectorInsertArray(Vector *restrict v, void *restrict array, size_t index, size_t count)
{
    if (v == NULL || array == NULL || v->data == NULL)
    {
        return 1;
    }
    if (index > v->count || v->count > (size_t)-1 - count)
    {
        return 1;
    }
    size_t x = v->count + count;
    if (x >= v->capacity)
    {
        size_t nc = v->capacity;
        while (nc < x)
        {
            if (nc > (size_t)-1 / 2)
            {
                return 1;
            }
            nc <<= 1;
        }
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *s = v->data + (v->item_size * index);
    memmove(s + (v->item_size * count), s, v->item_size * (v->count - index));
    memcpy(s, array, v->item_size * count);
    v->count = x;
    return 0;
}

int _VectorInsertArray(Vector *restrict v, void *restrict array, size_t index, size_t count)
{
    size_t x = v->count + count;
    if (x >= v->capacity)
    {
        size_t nc = v->capacity;
        while (nc < x)
        {
            nc <<= 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    unsigned char *s = v->data + (v->item_size * index);
    memmove(s + (v->item_size * count), s, v->item_size * (v->count - index));
    memcpy(s, array, v->item_size * count);
    v->count = x;
    return 0;
}

int VectorAddVector(Vector *dest, Vector *v)
{
    if (dest == NULL || v == NULL || dest->data == NULL || v->data == NULL)
    {
        return 1;
    }
    if (dest->item_size != v->item_size || dest->count > (size_t)-1 - v->count) //TODO: Check if both have the same item_size
    {
        return 1;
    }

    size_t x = dest->count + v->count;
    if (x >= dest->capacity)
    {
        size_t nc = dest->capacity;
        while (nc < x)
        {
            if (nc > (size_t)-1 / 2)
            {
                return 1;
            }
            nc <<= 1;
        }
        if (nc > (size_t)-1 / dest->item_size)
        {
            return 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(dest->data, nc * dest->item_size)) == NULL)
        {
            return 1;
        }
        dest->capacity = nc;
        dest->data = tmp;
    }
    memcpy(dest->data + (dest->item_size * dest->count), v->data, v->item_size * v->count);
    dest->count = x;
    return 0;
}

int VectorAddArray(Vector *restrict v, void *restrict array, size_t count)
{
    if (v == NULL || array == NULL || v->data == NULL || v->count > (size_t)-1 - count)
    {
        return 1;
    }
    size_t x = v->count + count;
    if (x >= v->capacity)
    {
        size_t nc = v->capacity;
        while (nc < x)
        {
            if (nc > (size_t)-1 / 2)
            {
                return 1;
            }
            nc <<= 1;
        }
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    memcpy(v->data + (v->item_size * v->count), array, v->item_size * count);
    v->count = x;
    return 0;
}

int VectorReverse(Vector *v)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    unsigned char tmp[v->item_size];
    unsigned char *a = v->data;
    unsigned char *b = v->data + (v->item_size * (v->count - 1));

    while (a < b)
    {
        memcpy(tmp, a, v->item_size);
        memcpy(a, b, v->item_size);
        memcpy(b, tmp, v->item_size);

        a += v->item_size;
        b -= v->item_size;
    }
    return 0;
}

int VectorReverseRange(Vector *v, size_t a, size_t b)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (a >= b || b > v->count)
    {
        return 1;
    }
    unsigned char tmp[v->item_size];
    unsigned char *aa = v->data + (v->item_size * a);
    unsigned char *bb = v->data + (v->item_size * (b - 1));
    
    while (aa < bb)
    {
        memcpy(tmp, aa, v->item_size);
        memcpy(aa, bb, v->item_size);
        memcpy(bb, tmp, v->item_size);

        aa += v->item_size;
        bb -= v->item_size;
    }
    return 0;
}

int VectorReverseBytewise(Vector *v)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    unsigned char *a = v->data;
    unsigned char *b = v->data + (v->item_size * (v->count - 1));
    
    while (a < b)
    {
        for (size_t i = 0; i < v->item_size; i++)
        {
            unsigned char tmp = a[i];
            a[i] = b[i];
            b[i] = tmp;
        }
        a += v->item_size;
        b -= v->item_size;
    }
    return 0;
}

int VectorReverseRangeBytewise(Vector *v, size_t a, size_t b)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (a >= b || b > v->count)
    {
        return 1;
    }
    unsigned char *aa = v->data + (v->item_size * a);
    unsigned char *bb = v->data + (v->item_size * (b - 1));
    
    while (aa < bb)
    {
        for (size_t i = 0; i < v->item_size; i++)
        {
            unsigned char tmp = aa[i];
            aa[i] = bb[i];
            bb[i] = tmp;
        }
        aa += v->item_size;
        bb -= v->item_size;
    }
    return 0;
}

int VectorReverseHeap(Vector *v)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    unsigned *tmp = malloc(v->item_size);
    if (tmp == NULL)
    {
        return 1;
    }
    unsigned char *a = v->data;
    unsigned char *b = v->data + (v->item_size * (v->count - 1));
    
    while (a < b)
    {
        memcpy(tmp, a, v->item_size);
        memcpy(a, b, v->item_size);
        memcpy(b, tmp, v->item_size);
        a += v->item_size;
        b -= v->item_size;
    }
    free(tmp);
    return 0;
}

int VectorReverseRangeHeap(Vector *v, size_t a, size_t b)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (a >= b || b > v->count)
    {
        return 1;
    }
    unsigned char *tmp = malloc(v->item_size);
    if (tmp == NULL)
    {
        return 1;
    }
    unsigned char *aa = v->data + (v->item_size * a);
    unsigned char *bb = v->data + (v->item_size * (b - 1));
    
    while (aa < bb)
    {
        memcpy(tmp, aa, v->item_size);
        memcpy(aa, bb, v->item_size);
        memcpy(bb, tmp, v->item_size);
        aa += v->item_size;
        bb -= v->item_size;
    }
    free(tmp);
    return 0;
}

int VectorEnsureCapacity(Vector *v, size_t capacity)
{
    if (v == NULL)
    {
        return 1;
    }
    if (v->capacity < capacity)
    {
        size_t nc = v->capacity;
        while (nc < capacity)
        {
            if (nc > (size_t)-1 / 2)
            {
                return 1;
            }
            nc <<= 1;
        }
        if (nc > (size_t)-1 / v->item_size)
        {
            return 1;
        }
        unsigned char *tmp;
        if ((tmp = realloc(v->data, nc * v->item_size)) == NULL)
        {
            return 1;
        }
        v->capacity = nc;
        v->data = tmp;
    }
    return 0;
}

void *VectorGetAt(Vector *v, size_t index)
{
    if (index >= v->count)
    {
        return NULL;
    }
    return (void *)(v->data + (index * v->item_size));
}

void *__VectorGet(Vector *v, const void *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!memcmp(target_addr, value, v->item_size))
        {
            return (void *)(v->data + (v->item_size * i));     
        }
    }
    return NULL;
}

void *__VectorGetStr(Vector *v, const char *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!strcmp(*(char **)target_addr, value))
        {
            return (void *)target_addr;
        }
    }
    return NULL;
}

void *VectorGetData(Vector *v)
{
    return (void *)v->data;
}

int VectorReplace(Vector *v, size_t index, const void *value)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0)
    {
        return 1;
    }
    if (index >= v->count)
    {
        return 1;
    }
    memcpy(v->data + (index * v->item_size), value, v->item_size);   
    return 0;
}

void _VectorReplace(Vector *v, size_t index, const void *value)
{
    memcpy(v->data + (index * v->item_size), value, v->item_size);
}

int VectorCopyRangeTo(Vector *restrict v, size_t index, void *restrict array)
{
    if (v == NULL || v->data == NULL || v->count == 0 || v->item_size == 0) 
    {
        return 1;
    }
    if (index >= v->count)
    {
        return 1;
    }
    unsigned char *target_addr = v->data + (v->item_size * index);
    memcpy(array, target_addr, v->item_size * (v->count - index));
    return 0;
}

void VectorCopyTo(Vector *restrict v, void *restrict array)
{
    memcpy(array, v->data, v->item_size * v->count);
}

size_t __VectorGetIndex(Vector *v, const void *value)
{
    unsigned char *target_addr;
    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!memcmp(target_addr, value, v->item_size))
        {
            return i;     
        }
    }
    return -1;
}

size_t __VectorGetIndexStr(Vector *v, const char *value)
{
    unsigned char *target_addr;

    for (size_t i = 0; i < v->count; i++)
    {
        target_addr = v->data + (v->item_size * i);
        if (!strcmp(*(char **)target_addr, value))
        {
            return i;
        }
    }
    return -1;
}

void VectorClear(Vector *v)
{
    if (v == NULL || v->data == NULL || v->item_size == 0 || v->capacity == 0)
    {
        return;
    }
    if (v->capacity > (size_t)-1 / v->item_size)
    {
        return;
    }
    memset(v->data, 0, v->item_size * v->capacity);
}

void VectorFree(Vector *v)
{
    if (v == NULL)
    {
        return;
    }
    v->item_size = 0;
    v->count = 0;
    v->capacity = 0;
    free(v->data);
    v->data = NULL;
}
