#include <algorithm>
#include <cassert>
#include <cstddef>
#include <stdexcept>

namespace draw {
  struct p_t {
    int x, y;
  };
  bool operator==(p_t a, p_t b);
  bool operator!=(p_t a, p_t b);

  struct IDraw {
    virtual p_t begin() const = 0;
    virtual p_t next(p_t curr) const = 0;
    virtual ~IDraw() = default;
  };

  template< class T >
  T* extend(const T* a, size_t sz, size_t d) {
    T* r = new T[sz + d];
    for (size_t i = 0; i < sz; ++i) {
      try {
        r[i] = a[i];
      } catch (...) {
        delete [] r;
        throw;
      }
    }
    return r;
  }

  void points(const IDraw& shp, p_t** pts, size_t& sz);

  struct Pt: IDraw {
    explicit Pt(p_t t);
    p_t begin() const override;
    p_t next(p_t) const override;
   private:
    p_t a;
  };

  struct Rect: IDraw {
    Rect(p_t a, p_t b);
    p_t begin() const override;
    p_t next(p_t curr) const override;
   private:
    p_t lb, rt;
  };
}

int main() {
  using draw::p_t;
  draw::IDraw* shp[2] = {};
  try {
    shp[0] = new draw::Pt(p_t{1, 2});
    shp[1] = new draw::Rect(p_t{4, 3}, p_t{1, 1});
  } catch (...) {
    delete shp[0];
    delete shp[1];
    return 2;
  }

  p_t* dots[2] = {};
  size_t sizes[2] = {};
  int err = 0;
  for (size_t i = 0; i < 2; ++i) {
    try {
      draw::points(*shp[i], dots + i, sizes[i]);
    } catch (...) {
      err = 1;
      break;
    }
  }

  if (err == 0) {
    assert(sizes[0] == 1);
    assert((dots[0][0] == p_t{1, 2}));
    assert(sizes[1] == 10);
    assert((dots[1][0] == p_t{1, 1}));
    assert((dots[1][3] == p_t{4, 1}));
    assert((dots[1][5] == p_t{4, 3}));
    assert((dots[1][9] == p_t{1, 2}));
  }

  for (size_t i = 0; i < 2; ++i) {
    delete [] dots[i];
    delete shp[i];
  }
  return err;
}

bool draw::operator==(p_t a, p_t b) {
  return a.x == b.x && a.y == b.y;
}

bool draw::operator!=(p_t a, p_t b) {
  return !(a == b);
}

void draw::points(const IDraw& shp, p_t** pts, size_t& sz) {
  size_t cap = 1;
  size_t cnt = 0;
  p_t* res = new p_t[cap];
  try {
    p_t first = shp.begin();
    p_t curr = first;
    do {
      if (cnt == cap) {
        p_t* tmp = extend(res, cnt, cnt);
        delete [] res;
        res = tmp;
        cap *= 2;
      }
      res[cnt++] = curr;
      curr = shp.next(curr);
    } while (curr != first);
  } catch (...) {
    delete [] res;
    throw;
  }
  sz = cnt;
  *pts = res;
}

draw::Pt::Pt(p_t t):
  a{t}
{}

draw::p_t draw::Pt::begin() const {
  return a;
}

draw::p_t draw::Pt::next(p_t) const {
  return a;
}

draw::Rect::Rect(p_t a, p_t b):
  lb{std::min(a.x, b.x), std::min(a.y, b.y)},
  rt{std::max(a.x, b.x), std::max(a.y, b.y)}
{
  if (lb.x == rt.x || lb.y == rt.y) {
    throw std::invalid_argument("bad rect");
  }
}

draw::p_t draw::Rect::begin() const {
  return lb;
}

draw::p_t draw::Rect::next(p_t curr) const {
  if (curr.y == lb.y && curr.x < rt.x) {
    return p_t{curr.x + 1, curr.y};
  }
  if (curr.x == rt.x && curr.y < rt.y) {
    return p_t{curr.x, curr.y + 1};
  }
  if (curr.y == rt.y && curr.x > lb.x) {
    return p_t{curr.x - 1, curr.y};
  }
  return p_t{curr.x, curr.y - 1};
}
