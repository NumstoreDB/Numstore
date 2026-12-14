package com.numstore;

import java.util.ArrayList;
import java.util.List;

public final class Database implements AutoCloseable {
  private long handle;

  private Database(long handle) {
    this.handle = handle;
  }

  public static Database open(String path) {
    if (path == null) {
      throw new IllegalArgumentException("path cannot be null");
    }
    return new Database(Native.open(path));
  }

  public Transaction begin() {
    return new Transaction(this, Native.begin(requireOpen()));
  }

  public Plan plan(String query) {
    if (query == null) {
      throw new IllegalArgumentException("query cannot be null");
    }
    return new Plan(this, Native.planCreate(requireOpen(), query));
  }

  public List<Variable> getAllVars(Transaction txn) {
    long[] handles = Native.getAllVars(requireOpen(), txn == null ? 0L : txn.handle());
    List<Variable> out = new ArrayList<>(handles.length);
    for (long h : handles) {
      out.add(new Variable(h));
    }
    return out;
  }

  boolean isOpen() {
    return handle != 0L;
  }

  long requireOpen() {
    if (handle == 0L) {
      throw new IllegalStateException("database is closed");
    }
    return handle;
  }

  @Override
  public void close() {
    if (handle != 0L) {
      long h = handle;
      handle = 0L;
      Native.close(h);
    }
  }
}
