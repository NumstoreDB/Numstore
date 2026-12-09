/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#include "ns_jni.h"

#include "ns_csx_assert.h"
#include "ns_error.h"
#include "ns_nsdb.h"
#include "os/ns_malloc.h"
#include "os/ns_os.h"
#include "types/ns_types.h"
#include "types/ns_variables.h"
#include "var/ns_var_algorithms.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

//////////////////////////////// Helpers

static inline void *
to_ptr (jlong h)
{
  return (void *)(uintptr_t)h;
}

static inline jlong
to_jlong (void *p)
{
  return (jlong)(uintptr_t)p;
}

static jstring
new_jstring_from_len (JNIEnv *env, const char *data, size_t len)
{
  char *buf = malloc (len + 1);
  if (buf == NULL) {
    jclass oom = (*env)->FindClass (env, "java/lang/OutOfMemoryError");
    if (oom != NULL) {
      (*env)->ThrowNew (env, oom, "failed to allocate string buffer");
    }
    return NULL;
  }
  memcpy (buf, data, len);
  buf[len]    = '\0';

  jstring out = (*env)->NewStringUTF (env, buf);
  free (buf);
  return out;
}

//////////////////////////////// Error handling

static void
_jni_throw (JNIEnv *env, const char *msg)
{
  jclass cls = (*env)->FindClass (env, "com/numstore/NumstoreException");
  if (cls != NULL) {
    (*env)
        ->ThrowNew (env, cls, (msg != NULL && msg[0] != '\0') ? msg : "numstore operation failed");
  }
}

static void
_jni_throw_from_e (JNIEnv *env, error *e)
{
  ASSERT (e->cause_code < 0);
  _jni_throw (env, (e->cmlen > 0) ? e->cause_msg : "numstore operation failed");
}

static void
_jni_throw_and_free (JNIEnv *env, struct nsdb *ns, char *msg)
{
  _jni_throw (env, msg);
  ns->mem.table->free (ns->mem.self, msg);
}

static bool
_jni_throw_pending (JNIEnv *env, struct nsdb *ns, struct nsdb_txn *txn)
{
  char *db_msg = (char *)nsdb_consume_error (ns, true);
  if (txn == NULL) {
    if (db_msg == NULL) {
      return false;
    }
    _jni_throw_and_free (env, ns, db_msg);
    return true;
  }

  char *txn_msg = (char *)nsdb_txn_consume_error (ns, txn, true);
  if (txn_msg == NULL) {
    if (db_msg == NULL) {
      return false;
    }
    _jni_throw_and_free (env, ns, db_msg);
    return true;
  }

  if (db_msg != NULL) {
    ns->mem.table->free (ns->mem.self, db_msg);
  }
  _jni_throw_and_free (env, ns, txn_msg);
  return true;
}

static void
_jni_throw_from_nsdb (JNIEnv *env, struct nsdb *ns, struct nsdb_txn *txn)
{
  if (!_jni_throw_pending (env, ns, txn)) {
    _jni_throw (env, "numstore operation failed");
  }
}

static void
_jni_throw_from_plan (JNIEnv *env, struct nsdb_plan *plan, struct nsdb_txn *txn)
{
  _jni_throw_from_nsdb (env, plan->parent, txn);
}

//////////////////////////////// Database lifecycle

static struct nsdb *
_jni_db_open (const char *path, error *e)
{
  struct i_mem mem = default_mem ();
  struct i_os  os;
  if (system_os_create (mem, &os, e) < 0) {
    return NULL;
  }

  struct nsdb *db = nsdb_open (path, mem, os, e);
  if (db == NULL) {
    system_os_free (os);
    return NULL;
  }

  if (nsdb_init_numstore (db, e) < 0) {
    nsdb_close (db, e);
    system_os_free (os);
    return NULL;
  }

  nsdb_allow_auto_txn (db);
  return db;
}

static err_t
_jni_db_close (struct nsdb *db)
{
  const struct i_os os  = db->os;
  error             e   = error_create ();
  const err_t       ret = nsdb_close (db, &e);
  system_os_free (os);
  return ret;
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_open (JNIEnv *env, jclass cls, jstring jpath)
{
  (void)cls;
  const char *path = (*env)->GetStringUTFChars (env, jpath, NULL);
  if (path == NULL) {
    return 0;
  }

  error        e  = error_create ();
  struct nsdb *ns = _jni_db_open (path, &e);
  (*env)->ReleaseStringUTFChars (env, jpath, path);

  if (ns == NULL) {
    _jni_throw_from_e (env, &e);
    return 0;
  }
  return to_jlong (ns);
}

JNIEXPORT void JNICALL
Java_com_numstore_Native_close (JNIEnv *env, jclass cls, jlong jdb)
{
  (void)cls;
  struct nsdb *ns = to_ptr (jdb);
  if (_jni_db_close (ns) < 0) {
    _jni_throw (env, "Failed to close numstore database");
  }
}

//////////////////////////////// Transactions

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_begin (JNIEnv *env, jclass cls, jlong jdb)
{
  (void)cls;
  struct nsdb     *ns  = to_ptr (jdb);
  error            e   = error_create ();
  struct nsdb_txn *txn = nsdb_begin (ns, &e);
  if (txn == NULL) {
    _jni_throw_from_e (env, &e);
    return 0;
  }
  return to_jlong (txn);
}

JNIEXPORT void JNICALL
Java_com_numstore_Native_commit (JNIEnv *env, jclass cls, jlong jdb, jlong jtxn)
{
  (void)cls;
  struct nsdb     *db  = to_ptr (jdb);
  struct nsdb_txn *txn = to_ptr (jtxn);
  if (nsdb_commit (db, txn) < 0) {
    _jni_throw_from_nsdb (env, db, NULL);
  }
}

JNIEXPORT void JNICALL
Java_com_numstore_Native_rollback (JNIEnv *env, jclass cls, jlong jdb, jlong jtxn)
{
  (void)cls;
  struct nsdb     *db  = to_ptr (jdb);
  struct nsdb_txn *txn = to_ptr (jtxn);
  if (nsdb_rollback (db, txn) < 0) {
    _jni_throw_from_nsdb (env, db, NULL);
  }
}

//////////////////////////////// Global operations

struct jni_visit_vars_ctx
{
  struct nsdb *db;
  jlong       *handles;
  size_t       len;
  size_t       cap;
};

static err_t
jni_visit_var_consumer (struct variable *_var, void *_ctx, error *e)
{
  struct jni_visit_vars_ctx *ctx = _ctx;

  if (ctx->len == ctx->cap) {
    size_t new_cap = (ctx->cap == 0) ? 8 : ctx->cap * 2;
    jlong *tmp     = realloc (ctx->handles, new_cap * sizeof (jlong));
    if (tmp == NULL) {
      return error_causef (e, ERR_NOMEM, "Failed to grow variable handle array");
    }
    ctx->handles = tmp;
    ctx->cap     = new_cap;
  }

  struct nsdb_var *var = nsdb_var_create (ctx->db->mem, e);
  if (var == NULL) {
    return error_trace (e);
  }

  if (var_copy (nsdb_var_var (var), _var, nsdb_var_alloc (var), e) < 0) {
    nsdb_var_free (var);
    return error_trace (e);
  }

  ctx->handles[ctx->len++] = to_jlong (var);
  return SUCCESS;
}

JNIEXPORT jlongArray JNICALL
Java_com_numstore_Native_getAllVars (JNIEnv *env, jclass cls, jlong jdb, jlong jtxn)
{
  (void)cls;
  (void)jtxn;
  struct nsdb              *db  = to_ptr (jdb);

  struct jni_visit_vars_ctx ctx = {
      .db      = db,
      .handles = NULL,
      .len     = 0,
      .cap     = 0,
  };

  error e = error_create ();
  if (ns_visit_variables (db->p, jni_visit_var_consumer, &ctx, &e) < 0) {
    for (size_t i = 0; i < ctx.len; i++) {
      nsdb_var_free ((struct nsdb_var *)to_ptr (ctx.handles[i]));
    }
    free (ctx.handles);
    _jni_throw_from_e (env, &e);
    return NULL;
  }

  jlongArray out = (*env)->NewLongArray (env, (jsize)ctx.len);
  if (out == NULL) {
    for (size_t i = 0; i < ctx.len; i++) {
      nsdb_var_free ((struct nsdb_var *)to_ptr (ctx.handles[i]));
    }
    free (ctx.handles);
    return NULL;
  }

  if (ctx.len > 0) {
    (*env)->SetLongArrayRegion (env, out, 0, (jsize)ctx.len, ctx.handles);
  }
  free (ctx.handles);
  return out;
}

//////////////////////////////// Plans

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_planCreate (JNIEnv *env, jclass cls, jlong jdb, jstring jquery)
{
  (void)cls;
  struct nsdb *db    = to_ptr (jdb);
  const char  *query = (*env)->GetStringUTFChars (env, jquery, NULL);
  if (query == NULL) {
    return 0;
  }

  error             e    = error_create ();
  struct nsdb_plan *plan = nsdb_plan_create (db, query, &e);
  (*env)->ReleaseStringUTFChars (env, jquery, query);

  if (plan == NULL) {
    _jni_throw_from_e (env, &e);
    return 0;
  }
  return to_jlong (plan);
}

JNIEXPORT void JNICALL
Java_com_numstore_Native_planClose (JNIEnv *env, jclass cls, jlong jplan)
{
  (void)env;
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  nsdb_plan_free (plan);
}

JNIEXPORT void JNICALL
Java_com_numstore_Native_planExecute (JNIEnv *env, jclass cls, jlong jplan, jlong jtxn)
{
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  struct nsdb_txn  *txn  = to_ptr (jtxn);

  if (nsdb_plan_execute (plan, txn) < 0) {
    _jni_throw_from_plan (env, plan, txn);
  }
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_planGetVar (JNIEnv *env, jclass cls, jlong jplan, jlong jtxn)
{
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  struct nsdb_txn  *txn  = to_ptr (jtxn);

  struct nsdb_var  *var  = nsdb_plan_get_var (plan, txn);
  if (var == NULL) {
    _jni_throw_pending (env, plan->parent, txn);
    return 0;
  }
  return to_jlong (var);
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_planRead (
    JNIEnv    *env,
    jclass     cls,
    jlong      jplan,
    jlong      jtxn,
    jbyteArray jdest,
    jint       offset,
    jint       len
)
{
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  struct nsdb_txn  *txn  = to_ptr (jtxn);

  jbyte            *buf  = (*env)->GetByteArrayElements (env, jdest, NULL);
  if (buf == NULL) {
    return -1;
  }

  sb_size ret = nsdb_plan_read (plan, txn, buf + offset, (b_size)len);
  (*env)->ReleaseByteArrayElements (env, jdest, buf, (ret < 0) ? JNI_ABORT : 0);

  if (ret < 0) {
    _jni_throw_from_plan (env, plan, txn);
    return -1;
  }
  return (jlong)ret;
}

JNIEXPORT jbyteArray JNICALL
Java_com_numstore_Native_planReadMalloc (JNIEnv *env, jclass cls, jlong jplan, jlong jtxn)
{
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  struct nsdb_txn  *txn  = to_ptr (jtxn);

  b_size            size = 0;
  void             *buf  = nsdb_plan_read_malloc (plan, txn, &size);
  if (buf == NULL) {
    _jni_throw_from_plan (env, plan, txn);
    return NULL;
  }

  if (size > (b_size)INT_MAX) {
    free (buf);
    _jni_throw (env, "result is too large for a Java byte[]");
    return NULL;
  }

  jbyteArray out = (*env)->NewByteArray (env, (jsize)size);
  if (out != NULL && size > 0) {
    (*env)->SetByteArrayRegion (env, out, 0, (jsize)size, (const jbyte *)buf);
  }
  free (buf);
  return out;
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_planWrite (
    JNIEnv    *env,
    jclass     cls,
    jlong      jplan,
    jlong      jtxn,
    jbyteArray jsrc,
    jint       offset,
    jint       len
)
{
  (void)cls;
  struct nsdb_plan *plan = to_ptr (jplan);
  struct nsdb_txn  *txn  = to_ptr (jtxn);

  jbyte            *buf  = (*env)->GetByteArrayElements (env, jsrc, NULL);
  if (buf == NULL) {
    return -1;
  }

  sb_size ret = nsdb_plan_write (plan, txn, buf + offset, (b_size)len);
  (*env)->ReleaseByteArrayElements (env, jsrc, buf, JNI_ABORT);

  if (ret < 0) {
    _jni_throw_from_plan (env, plan, txn);
    return -1;
  }
  return (jlong)ret;
}

//////////////////////////////// Variables

JNIEXPORT void JNICALL
Java_com_numstore_Native_varFree (JNIEnv *env, jclass cls, jlong jvar)
{
  (void)env;
  (void)cls;
  struct nsdb_var *var = to_ptr (jvar);
  nsdb_var_free (var);
}

JNIEXPORT jstring JNICALL
Java_com_numstore_Native_varName (JNIEnv *env, jclass cls, jlong jvar)
{
  (void)cls;
  struct nsdb_var *var  = to_ptr (jvar);
  struct string    name = nsdb_var_name (var);
  return new_jstring_from_len (env, name.data, (size_t)name.len);
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_varLength (JNIEnv *env, jclass cls, jlong jvar)
{
  (void)env;
  (void)cls;
  struct nsdb_var *var = to_ptr (jvar);
  return (jlong)nsdb_var_len (var);
}

JNIEXPORT jlong JNICALL
Java_com_numstore_Native_varTsize (JNIEnv *env, jclass cls, jlong jvar)
{
  (void)cls;
  struct nsdb_var *var = to_ptr (jvar);
  struct type     *t   = nsdb_var_type (var);
  if (t == NULL) {
    _jni_throw (env, "variable has no type");
    return -1;
  }
  return (jlong)type_byte_size (t);
}

JNIEXPORT jstring JNICALL
Java_com_numstore_Native_varType (JNIEnv *env, jclass cls, jlong jvar)
{
  (void)cls;
  struct nsdb_var *var = to_ptr (jvar);
  struct type     *t   = nsdb_var_type (var);
  if (t == NULL) {
    _jni_throw (env, "variable has no type");
    return NULL;
  }

  i32 needed = type_snprintf (NULL, 0, t);
  if (needed < 0) {
    _jni_throw (env, "failed to measure variable type");
    return NULL;
  }

  char *buf = malloc ((size_t)needed + 1);
  if (buf == NULL) {
    jclass oom = (*env)->FindClass (env, "java/lang/OutOfMemoryError");
    if (oom != NULL) {
      (*env)->ThrowNew (env, oom, "failed to allocate type string buffer");
    }
    return NULL;
  }

  i32 len = type_snprintf (buf, (u32)needed + 1, t);
  if (len < 0) {
    free (buf);
    _jni_throw (env, "failed to render variable type");
    return NULL;
  }

  jstring out = (*env)->NewStringUTF (env, buf);
  free (buf);
  return out;
}
