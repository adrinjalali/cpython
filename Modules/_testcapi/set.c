#include "parts.h"
#include "util.h"

// Test PySet_GET_SIZE() macro
static PyObject *
set_get_size(PyObject *self, PyObject *obj)
{
    NULLABLE(obj);
    RETURN_SIZE(PySet_GET_SIZE(obj));
}


// Get PySetObject.mask + 1
static PyObject*
set_get_table_size(PyObject *self_raw, PyObject *arg)
{
    PySetObject *set = _PySet_CAST(arg);
    Py_ssize_t table_size = set->mask + 1;
    return PyLong_FromSsize_t(table_size);
}


// gh-152235: subclasses of set and frozenset with their own tp_alloc.
static Py_ssize_t custom_alloc_calls = 0;

static PyObject *
counting_alloc(PyTypeObject *type, Py_ssize_t nitems)
{
    custom_alloc_calls++;
    return PyType_GenericAlloc(type, nitems);
}

static PyObject *
set_custom_alloc_calls(PyObject *self, PyObject *Py_UNUSED(ignored))
{
    return PyLong_FromSsize_t(custom_alloc_calls);
}

static PyTypeObject SetWithCustomAlloc_Type = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "_testcapi.SetWithCustomAlloc",
    .tp_basicsize = sizeof(PySetObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_alloc = counting_alloc,
};

static PyTypeObject FrozenSetWithCustomAlloc_Type = {
    PyVarObject_HEAD_INIT(NULL, 0)
    .tp_name = "_testcapi.FrozenSetWithCustomAlloc",
    .tp_basicsize = sizeof(PySetObject),
    .tp_flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE,
    .tp_alloc = counting_alloc,
};

static PyMethodDef test_methods[] = {
    {"set_get_size", set_get_size, METH_O},
    {"set_get_table_size", set_get_table_size, METH_O},
    {"set_custom_alloc_calls", set_custom_alloc_calls, METH_NOARGS},
    {NULL},
};

int
_PyTestCapi_Init_Set(PyObject *m)
{
    if (PyModule_AddFunctions(m, test_methods) < 0) {
        return -1;
    }

    if (PyModule_AddIntMacro(m, PySet_MINSIZE) < 0) {
        return -1;
    }

    SetWithCustomAlloc_Type.tp_base = &PySet_Type;
    if (PyModule_AddType(m, &SetWithCustomAlloc_Type) < 0) {
        return -1;
    }
    FrozenSetWithCustomAlloc_Type.tp_base = &PyFrozenSet_Type;
    if (PyModule_AddType(m, &FrozenSetWithCustomAlloc_Type) < 0) {
        return -1;
    }
    return 0;
}
