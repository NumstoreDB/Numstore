package com.numstore;

public final class Plan implements AutoCloseable {
  private final Database db;
  private long handle;

  Plan(Database db, long handle) {
    this.db = db;
    this.handle = handle;
  }

  public void execute(Transaction txn) {
    Native.planExecute(requireOpen(), txnHandle(txn));
  }

  public Variable getVar(Transaction txn) {
    long h = Native.planGetVar(requireOpen(), txnHandle(txn));
    return h == 0L ? null : new Variable(h);
  }

  public long read(Transaction txn, byte[] dest, int offset, int len) {
    checkBounds(dest, offset, len);
    return Native.planRead(requireOpen(), txnHandle(txn), dest, offset, len);
  }

  public long read(Transaction txn, byte[] dest) {
    return read(txn, dest, 0, dest.length);
  }

  public byte[] readAll(Transaction txn) {
    return Native.planReadMalloc(requireOpen(), txnHandle(txn));
  }

  public long write(Transaction txn, byte[] src, int offset, int len) {
    checkBounds(src, offset, len);
    return Native.planWrite(requireOpen(), txnHandle(txn), src, offset, len);
  }

  public long write(Transaction txn, byte[] src) {
    return write(txn, src, 0, src.length);
  }

  private long requireOpen() {
    if (handle == 0L) {
      throw new IllegalStateException("plan is closed");
    }
    if (!db.isOpen()) {
      throw new IllegalStateException("the database this plan belongs to is closed");
    }
    return handle;
  }

  private static long txnHandle(Transaction txn) {
    return txn == null ? 0L : txn.handle();
  }

  private static void checkBounds(byte[] buf, int offset, int len) {
    if (buf == null) {
      throw new IllegalArgumentException("buffer cannot be null");
    }
    if (offset < 0 || len < 0 || offset > buf.length - len) {
      throw new IndexOutOfBoundsException();
    }
  }

  @Override
  public void close() {
    if (handle != 0L) {
      long h = handle;
      handle = 0L;
      if (db.isOpen()) {
        Native.planClose(h);
      }
    }
  }
}
