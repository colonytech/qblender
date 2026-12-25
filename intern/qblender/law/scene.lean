import glean.speak
open glean

/-! scene. the scene every blender opens on: a cube, the ground it stands on, a light and a camera.
    here all of it is one nested world. the cube is 64 grains to an edge, each an address. the ground is grains
    without end, kept nowhere. the light is a ray from each grain to the sun. the camera is three numbers.
    a pixel is an observer: its ray meets a grain and counts it. the timeline is one rotor. -/
world scene nested where
  registers
    child[k < 2] : u64        -- the two worlds within
    t[k < 1]     : i64        -- the date, in 120ths of a second
    wide[k < 1]  : i64        -- the view, in device pixels
    tall[k < 1]  : i64
    fine[k < 1]  : i64
    rec[k < 2]   : i64        -- the record that crosses
    lit[k < 1]   : u64        -- one observer's pixel, and how many grains its ray met
    yaw[k < 1]   : i64        -- where the camera stands: around, up, and how far
    pitch[k < 1] : i64
    dist[k < 1]  : i64
    held[k < 2]  : i64        -- where the finger is
    moved[k < 1] : i64        -- how far it has gone since it was set down
    lens[k < 1]  : i64        -- how long its glass is
    sun[k < 2]   : i64        -- where the light comes from: across, and toward
    sunup[k < 1] : i64        -- and from how high
    spin[k < 1]  : u32        -- how far the cube has turned
    speed[k < 1] : u32        -- whether the timeline runs
  fns
    lo2(a, b) = a < b ? a : b
    hi2(a, b) = a > b ? a : b
    clamp(v, lo, hi) = v < lo ? lo : v > hi ? hi : v
    fold(a) = ((a >> 30) & 1) != 0 ? 1073741824 - (a & 1073741823) : a & 1073741823
    wave(z) = (z * (51472 - ((((z * z) >> 15) * (21166 - (((((z * z) >> 15) * 2611)) >> 15))) >> 15))) >> 16
    sinu(a) = ((a >> 31) & 1) != 0 ? 0 - wave(fold(a) >> 15) : wave(fold(a) >> 15)
    cosu(a) = sinu((a + 1073741824) & 4294967295)
    hash(a, b, c) = ((a * 73856093) ^ (b * 19349663) ^ (c * 83492791)) & 1048575
    never() = 4611686018427387904
    near(o, d, h) = d == 0 ? (o > 0 - h && o < h ? 0 - never() : never()) : lo2(((0 - h - o) << 16) / d, ((h - o) << 16) / d)
    far(o, d, h) = d == 0 ? (o > 0 - h && o < h ? never() : 0 - never()) : hi2(((0 - h - o) << 16) / d, ((h - o) << 16) / d)
    half() = 65536
    grain() = 2048
    focal(h, l) = (h * 7) / 5 + l
    around(a) = (536870912 + a) & 4294967295
    above(a) = clamp(417542144 + a, 310000000, 1000000000)
    away(a) = clamp(458752 + a, 196608, 3276800)
    sunx() = 0 - 9011
    suny() = 12780
    sunz() = 4915
    place(g, c) = g * c + c / 2
    bead(a, b, q) = clamp(256 - (((a * a + b * b) * 160) / (q * q)), 96, 256)
    tilt(a, b, la, lb, q) = (a * la + b * lb) / (2 * q)
    seen(tt, f) = clamp(((262144 * grain()) / (hi2(tt, 1) * f) - 512) / 4, 0, 256)
    soft(s, k) = 256 - (((256 - s) * k) >> 8)
    glow(base, light, s) = (((base * (88 + ((200 * light) >> 14))) >> 8) * s) >> 8
    haze(tt) = clamp((tt - 1500) / 40, 0, 230)
    blend(c, far2, k) = (c * (256 - k) + far2 * k) >> 8
    colour(r, g, b) = 4278190080 | (clamp(b, 0, 255) << 16) | (clamp(g, 0, 255) << 8) | clamp(r, 0, 255)

law lays(across, down, f) of scene {
  wide[0] += across
  tall[0] += down
  fine[0] += f
}

/-- the camera is set where blender's camera stands: around, up, how far, and how long its glass is -/
law aims(turn, lift, back, glass) of scene {
  yaw[0] += turn
  pitch[0] += lift
  dist[0] += back
  lens[0] += glass
}
/-- the light is set where blender's light stands -/
law suns(across, up, toward) of scene {
  sun[0] += across
  sunup[0] += up
  sun[1] += toward
}
/-- the cube is turned as blender has it turned -/
law turns(a) of scene {
  spin[0] += a
}

/-- the timeline: one rotor. rung j turns the cube 2^j dates -/
law spins(j) of scene {
  spin[0] += speed[0] != 0 && j < 32 ? (2982616 << j) & 4294967295 : 0
}
law crosses(n) of scene {
  rungs j of n { do spins }
  t[0] += n
}

/-- a finger set down: where it is, is kept -/
law grabs(x, y) of scene {
  rec[0] += x
  rec[1] += y
  held[0] <-> rec[0]
  held[1] <-> rec[1]
}
/-- a finger dragged: the camera goes round the cube the way the finger goes -/
law orbits(x, y) of scene {
  rec[0] += x
  rec[1] += y
  held[0] <-> rec[0]
  held[1] <-> rec[1]
  yaw[0] += (rec[0] - held[0]) * 2400000
  pitch[0] += (held[1] - rec[1]) * 1200000
  moved[0] += 1
}
/-- a finger lifted: if it never moved, the timeline starts or stops -/
law frees(x, y) of scene {
  when moved[0] == 0 { speed[0] ^= 1 }
  moved[0] <-> rec[0]
}
law touches(kind, x, y) of scene {
  when kind == 0 { do grabs }
  when kind == 1 { do orbits }
  when kind == 2 { do frees }
}

/-- one observer. its ray leaves the camera, meets a grain of the cube or of the ground, and asks that grain for its light -/
law sees(x, y) of scene {
  let ya = around(yaw[0])
  let pa = above(pitch[0])
  let sy = sinu(ya)
  let cy = cosu(ya)
  let sp = sinu(pa)
  let cp = cosu(pa)
  let dd = away(dist[0])
  let ox = (((dd * cp) >> 14) * sy) >> 14
  let oy = (dd * sp) >> 14
  let oz = (((dd * cp) >> 14) * cy) >> 14
  let u = x - wide[0] / 2
  let v = tall[0] / 2 - y
  let f = focal(tall[0], lens[0])
  let kx = sunx() + sun[0]
  let ky = suny() + sunup[0]
  let kz = sunz() + sun[1]
  let dx = u * cy - v * ((sp * sy) >> 14) - f * ((cp * sy) >> 14)
  let dy = v * cp - f * sp
  let dz = 0 - u * sy - v * ((sp * cy) >> 14) - f * ((cp * cy) >> 14)
  let ss = sinu(spin[0])
  let cs = cosu(spin[0])
  let lox = (ox * cs + oz * ss) >> 14
  let loz = (oz * cs - ox * ss) >> 14
  let ldx = (dx * cs + dz * ss) >> 14
  let ldz = (dz * cs - dx * ss) >> 14
  let llx = (kx * cs + kz * ss) >> 14
  let llz = (kz * cs - kx * ss) >> 14
  let h = half()
  let q = grain() / 2
  let nx = near(lox, ldx, h)
  let ny = near(oy, dy, h)
  let nz = near(loz, ldz, h)
  let n = hi2(hi2(nx, ny), nz)
  let m = lo2(lo2(far(lox, ldx, h), far(oy, dy, h)), far(loz, ldz, h))
  when n <= m && n > 0 {
    let px = lox + ((ldx * n) >> 16)
    let py = oy + ((dy * n) >> 16)
    let pz = loz + ((ldz * n) >> 16)
    let ax = nx == n ? 0 : ny == n ? 1 : 2
    let face = ax == 0 ? (px > 0 ? llx : 0 - llx) : ax == 1 ? (py > 0 ? ky : 0 - ky) : (pz > 0 ? llz : 0 - llz)
    let a1 = ax == 0 ? py : px
    let a2 = ax == 2 ? py : pz
    let l1 = ax == 0 ? ky : llx
    let l2 = ax == 2 ? ky : llz
    let g1 = clamp((a1 + h) / grain(), 0, 63)
    let g2 = clamp((a2 + h) / grain(), 0, 63)
    let o1 = a1 + h - place(g1, grain())
    let o2 = a2 + h - place(g2, grain())
    let k = seen(n, fine[0])
    let light = clamp(face + ((tilt(o1, o2, l1, l2, q) * k) >> 8), 0, 16384)
    let base = 200 + (((hash(g1, g2, ax * 2 + (face > 0 ? 1 : 0)) & 31) * k) >> 8)
    let c = glow(base, light, soft(bead(o1, o2, q), k))
    lit[0] ^= colour(c, (c * 250) >> 8, (c * 238) >> 8) | 4294967296
  }
  when !(n <= m && n > 0) {
    let tg = ((0 - h - oy) << 16) / lo2(dy, 0 - 1)
    let gx = ox + ((dx * tg) >> 16)
    let gz = oz + ((dz * tg) >> 16)
    let c1 = (gx + 1099511627776) / grain()
    let c2 = (gz + 1099511627776) / grain()
    let o1 = gx + 1099511627776 - place(c1, grain())
    let o2 = gz + 1099511627776 - place(c2, grain())
    let glx = (gx * cs + gz * ss) >> 14
    let glz = (gz * cs - gx * ss) >> 14
    let n2 = hi2(hi2(near(glx, llx, h), near(1 - h, ky, h)), near(glz, llz, h))
    let m2 = lo2(lo2(far(glx, llx, h), far(1 - h, ky, h)), far(glz, llz, h))
    let dark = n2 <= m2 && m2 > 0
    let k = seen(tg, fine[0])
    let light = dark ? 0 : clamp(ky + ((tilt(o1, o2, kx, kz, q) * k) >> 8), 0, 16384)
    let base = 178 + (((hash(c1, c2, 7) & 15) * k) >> 8)
    let c = glow(base, light, soft(bead(o1, o2, q), k))
    let z = haze(tg)
    lit[0] ^= colour(blend(c, 196, z), blend((c * 252) >> 8, 204, z), blend((c * 246) >> 8, 214, z)) | (dark ? 8589934592 : 4294967296)
  }
}
law lights(x, y, under) of scene { lit[0] ^= under }
law rests(x, y, span, since) of scene { when speed[0] == 0 && moved[0] == 0 { rec[0] += 1 } }
law tells() of scene { rec[0] += 262144 }

def main : IO Unit := speak "" scene [lays.c, aims.c, suns.c, turns.c, spins.c, crosses.c, grabs.c, orbits.c, frees.c, touches.c, sees.c, lights.c, rests.c, tells.c]
