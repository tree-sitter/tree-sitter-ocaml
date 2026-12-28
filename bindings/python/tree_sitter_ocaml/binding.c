#include <Python.h>

typedef struct TSLanguage TSLanguage;

TSLanguage *tree_sitter_ocaml(void);
TSLanguage *tree_sitter_ocaml_interface(void);
TSLanguage *tree_sitter_ocaml_type(void);

static PyObject* _binding_language_ocaml(PyObject *Py_UNUSED(self), PyObject *Py_UNUSED(args)) {
    return PyCapsule_New(tree_sitter_ocaml(), "tree_sitter.Language", NULL);
}

static PyObject* _binding_language_ocaml_interface(PyObject *Py_UNUSED(self), PyObject *Py_UNUSED(args)) {
    return PyCapsule_New(tree_sitter_ocaml_interface(), "tree_sitter.Language", NULL);
}

static PyObject* _binding_language_ocaml_type(PyObject *Py_UNUSED(self), PyObject *Py_UNUSED(args)) {
    return PyCapsule_New(tree_sitter_ocaml_type(), "tree_sitter.Language", NULL);
}

static PyMethodDef methods[] = {
    {"language_ocaml", _binding_language_ocaml, METH_NOARGS,
     PyDoc_STR("Get the tree-sitter language for OCaml.")},
    {"language_ocaml_interface", _binding_language_ocaml_interface, METH_NOARGS,
     PyDoc_STR("Get the tree-sitter language for OCaml interfaces.")},
    {"language_ocaml_type", _binding_language_ocaml_type, METH_NOARGS,
     PyDoc_STR("Get the tree-sitter language for OCaml types.")},
    {NULL, NULL, 0, NULL}
};

#ifdef Py_TARGET_ABI3T
PyABIInfo_VAR(abi_info);

static PySlot slots[] = {
    PySlot_STATIC_DATA(Py_mod_abi, &abi_info),
    PySlot_STATIC_DATA(Py_mod_name, "_binding"),
    PySlot_STATIC_DATA(Py_mod_methods, methods),
    PySlot_DATA(Py_mod_multiple_interpreters, Py_MOD_PER_INTERPRETER_GIL_SUPPORTED),
    PySlot_DATA(Py_mod_gil, Py_MOD_GIL_NOT_USED),
    PySlot_END,
};

PyMODEXPORT_FUNC PyModExport__binding(void) { return slots; }
#else
static struct PyModuleDef_Slot slots[] = {
#ifdef Py_GIL_DISABLED
    {Py_mod_gil, Py_MOD_GIL_NOT_USED},
#endif
    {0, NULL},
};

static struct PyModuleDef module = {
    .m_base = PyModuleDef_HEAD_INIT,
    .m_name = "_binding",
    .m_methods = methods,
    .m_slots = slots,
};

PyMODINIT_FUNC PyInit__binding(void) {
    return PyModuleDef_Init(&module);
}

#endif
