/*++
Copyright (c) 2020 Microsoft Corporation

Module Name:

    intblast.cpp

Abstract:

    Regression tests for intblast.

--*/

#include "api/z3.h"
#include "util/debug.h"

void tst_intblast() {
    Z3_config cfg = Z3_mk_config();
    Z3_context ctx = Z3_mk_context(cfg);
    Z3_solver s = Z3_mk_solver(ctx);
    Z3_solver_inc_ref(ctx, s);

    Z3_params p = Z3_mk_params(ctx);
    Z3_params_inc_ref(ctx, p);
    Z3_params_set_uint(ctx, p, Z3_mk_string_symbol(ctx, "smt.bv.solver"), 2);
    Z3_solver_set_params(ctx, s, p);

    Z3_sort bv32 = Z3_mk_bv_sort(ctx, 32);
    Z3_sort int_sort = Z3_mk_int_sort(ctx);

    Z3_ast x = Z3_mk_const(ctx, Z3_mk_string_symbol(ctx, "x"), bv32);
    Z3_ast y = Z3_mk_const(ctx, Z3_mk_string_symbol(ctx, "y"), bv32);

    Z3_ast x_i = Z3_mk_bv2int(ctx, x, false);
    Z3_ast y_i = Z3_mk_bv2int(ctx, y, false);
    Z3_ast bound = Z3_mk_numeral(ctx, "3329", int_sort);

    Z3_ast x_lt = Z3_mk_lt(ctx, x_i, bound);
    Z3_ast y_lt = Z3_mk_lt(ctx, y_i, bound);
    Z3_solver_assert(ctx, s, x_lt);
    Z3_solver_assert(ctx, s, y_lt);

    Z3_ast x_plus_y = Z3_mk_bvadd(ctx, x, y);
    Z3_ast x_plus_y_i = Z3_mk_bv2int(ctx, x_plus_y, false);
    Z3_ast args[2] = {x_i, y_i};
    Z3_ast sum_i = Z3_mk_add(ctx, 2, args);
    Z3_ast bridge = Z3_mk_eq(ctx, x_plus_y_i, sum_i);
    Z3_solver_assert(ctx, s, Z3_mk_not(ctx, bridge));

    ENSURE(Z3_solver_check(ctx, s) == Z3_L_FALSE);

    Z3_params_dec_ref(ctx, p);
    Z3_solver_dec_ref(ctx, s);
    Z3_del_context(ctx);
    Z3_del_config(cfg);
}
