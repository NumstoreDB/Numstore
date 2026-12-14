package com.numstore;

public final class Transaction implements AutoCloseable {
  private final Database db;
  private long handle;

  Transaction(Database db, long handle) {
    this.db = db;
    this.handle = handle;
  }

  public void commit() {
    long h = takeHandle();
    Native.commit(db.requireOpen(), h);
  }

  public void rollback() {
    long h = takeHandle();
    Native.rollback(db.requireOpen(), h);
  }

  long handle() {
    if (handle == 0L) {
      throw new IllegalStateException("transaction is already closed");
    }
    return handle;
  }

  private long takeHandle() {
    long h = handle();
    handle = 0L;
    return h;
  }

  @Override
  public void close() {
    if (handle != 0L && db.isOpen()) {
      rollback();
    }
  }
}
