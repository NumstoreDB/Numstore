package com.numstore;

public final class Variable implements AutoCloseable {
  private long handle;

  Variable(long handle) {
    this.handle = handle;
  }

  public String name() {
    return Native.varName(requireOpen());
  }

  public long length() {
    return Native.varLength(requireOpen());
  }

  public long tsize() {
    return Native.varTsize(requireOpen());
  }

  public String type() {
    return Native.varType(requireOpen());
  }

  private long requireOpen() {
    if (handle == 0L) {
      throw new IllegalStateException("variable is closed");
    }
    return handle;
  }

  @Override
  public void close() {
    if (handle != 0L) {
      long h = handle;
      handle = 0L;
      Native.varFree(h);
    }
  }
}
