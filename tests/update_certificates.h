// SPDX-License-Identifier: AGPL-3.0-only
//
// Certificates for the tests of the updates from an own address.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#pragma once

#include <QByteArray>

// --- Version ------------------------------------------------------------
// update_certificates.h 0.0.30

// --- Version history ----------------------------------------------------
// v0.0.30: Initial release

// Made for these tests: they prove nothing to anybody else.

// For "localhost" and 127.0.0.1 too, but not the one of the server
inline const QByteArray kOtherCertificate = R"(-----BEGIN CERTIFICATE-----
MIIBmzCCAUGgAwIBAgIUOI+gEs425lgMonOc9Z6SHnnC3cQwCgYIKoZIzj0EAwIw
FDESMBAGA1UEAwwJbG9jYWxob3N0MCAXDTI3MDEwMjEzMDIwMloYDzIxMjYxMjA5
MTMwMjAyWjAUMRIwEAYDVQQDDAlsb2NhbGhvc3QwWTATBgcqhkjOPQIBBggqhkjO
PQMBBwNCAARRTTuYruaArAvwhn3+KJEgaquiDDK9/26M8DRwspdx5r0KEfEYW9UQ
803pj3odwDx/plxeDXZRyfkfVBoJtQkxo28wbTAdBgNVHQ4EFgQUsF3TCwGbwxMK
2eHDzLBE855CIOowHwYDVR0jBBgwFoAUsF3TCwGbwxMK2eHDzLBE855CIOowDwYD
VR0TAQH/BAUwAwEB/zAaBgNVHREEEzARgglsb2NhbGhvc3SHBH8AAAEwCgYIKoZI
zj0EAwIDSAAwRQIgZO6cNPNsI8w7kFr+ClUZq3r5d0Um3j5roXPT7SxWcOQCIQDI
1yapDPrlPs1P3dRecJDRdYpod5CpG5IRtadANd+htQ==
-----END CERTIFICATE-----
)";
// Its key
inline const QByteArray kOtherKey = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgjmhMvRcuIqtewfZi
2p5a5ek/RMiNcj61aa7JK36WPguhRANCAARRTTuYruaArAvwhn3+KJEgaquiDDK9
/26M8DRwspdx5r0KEfEYW9UQ803pj3odwDx/plxeDXZRyfkfVBoJtQkx
-----END PRIVATE KEY-----
)";
// For "updates.example"
inline const QByteArray kWrongNameCertificate = R"(-----BEGIN CERTIFICATE-----
MIIBpzCCAU2gAwIBAgIUOhtCm5jrzOfvWFt44j1iu4EBVekwCgYIKoZIzj0EAwIw
GjEYMBYGA1UEAwwPdXBkYXRlcy5leGFtcGxlMCAXDTI3MDEwMjEzMDIwMloYDzIx
MjYxMjA5MTMwMjAyWjAaMRgwFgYDVQQDDA91cGRhdGVzLmV4YW1wbGUwWTATBgcq
hkjOPQIBBggqhkjOPQMBBwNCAASiSTkM2KHmj7CfTuhPWhxwv20P01XMZBNb2ip+
+4WnAtjj154Nsri0TilABdvqIfQi3vzGWZNqyIsp8Qno8fmso28wbTAdBgNVHQ4E
FgQU/KS8Pt4LPOrF53BTIa81b44UXwEwHwYDVR0jBBgwFoAU/KS8Pt4LPOrF53BT
Ia81b44UXwEwDwYDVR0TAQH/BAUwAwEB/zAaBgNVHREEEzARgg91cGRhdGVzLmV4
YW1wbGUwCgYIKoZIzj0EAwIDSAAwRQIhAMBAia9tEjFATbPbayn6o/wS5bVgwtZa
QFHdyd/KooTjAiA6vU8LPN6PvW1iE3JeCNPqEwERKbSKGSAuRx0/QlKXAw==
-----END CERTIFICATE-----
)";
// Its key
inline const QByteArray kWrongNameKey = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgXxxeiThr2fNCSYcv
k02vSX4O5vGAb6BbkmUUb/PnLoChRANCAASiSTkM2KHmj7CfTuhPWhxwv20P01XM
ZBNb2ip++4WnAtjj154Nsri0TilABdvqIfQi3vzGWZNqyIsp8Qno8fms
-----END PRIVATE KEY-----
)";
// For "localhost" and 127.0.0.1, until 1 January 2021
inline const QByteArray kExpiredCertificate = R"(-----BEGIN CERTIFICATE-----
MIIBmTCCAT+gAwIBAgIULfgHyqw8vPnSsKJWQC06/8CnNhEwCgYIKoZIzj0EAwIw
FDESMBAGA1UEAwwJbG9jYWxob3N0MB4XDTIwMDEwMTAwMDAwMFoXDTIxMDEwMTAw
MDAwMFowFDESMBAGA1UEAwwJbG9jYWxob3N0MFkwEwYHKoZIzj0CAQYIKoZIzj0D
AQcDQgAEOF/w9zotyZ9U4UXq7K4nn3UUKRp2qaoBJGxzpSyYj67k4By9vzMrc/8h
tmWCJNrEIItym54g1H+vTRlm66ZGS6NvMG0wHQYDVR0OBBYEFNN9ndlTBQUw4YCn
JVLqOiubAm+7MB8GA1UdIwQYMBaAFNN9ndlTBQUw4YCnJVLqOiubAm+7MA8GA1Ud
EwEB/wQFMAMBAf8wGgYDVR0RBBMwEYIJbG9jYWxob3N0hwR/AAABMAoGCCqGSM49
BAMCA0gAMEUCIHJle25cr28iEXlZ5PTdXFSMnx4pq7As2KnfT+VMR2VnAiEA7YhQ
Tsjzz6PtAhEhHCKjcWvx7CM7t4B/FuUAdLv4ouU=
-----END CERTIFICATE-----
)";
// Its key
inline const QByteArray kExpiredKey = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQg5Kef7Sz+rYAyLg/a
63kr1LD3JbirvXDwT7cj5fUDBJ+hRANCAAQ4X/D3Oi3Jn1ThRersriefdRQpGnap
qgEkbHOlLJiPruTgHL2/Mytz/yG2ZYIk2sQgi3KbniDUf69NGWbrpkZL
-----END PRIVATE KEY-----
)";
// Of an authority of its own, which signed the next one
inline const QByteArray kAuthorityCertificate = R"(-----BEGIN CERTIFICATE-----
MIIBrTCCAVOgAwIBAgIUM+zTcVk55yE7UZqMhWGA+KXUMv0wCgYIKoZIzj0EAwIw
HDEaMBgGA1UEAwwRRXhhbXBsZSBBdXRob3JpdHkwIBcNMjcwMTAyMTMwMjAyWhgP
MjEyNjEyMDkxMzAyMDJaMBwxGjAYBgNVBAMMEUV4YW1wbGUgQXV0aG9yaXR5MFkw
EwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE6PpWtW2VNTfJY7SikC8qe/kokcMNo1Z0
5whMYpGqCUaeDF+RWTRINv4zu5NvvHzurbwOh8OKVyCf9xaNc6EptKNxMG8wHQYD
VR0OBBYEFNHyOH+2FeKDL2qPH3io8kLC18/RMB8GA1UdIwQYMBaAFNHyOH+2FeKD
L2qPH3io8kLC18/RMA8GA1UdEwEB/wQFMAMBAf8wHAYDVR0RBBUwE4IRYXV0aG9y
aXR5LmV4YW1wbGUwCgYIKoZIzj0EAwIDSAAwRQIgSNYZm1fAJw2XrdFClA9cwDse
gsvoQStjZYcQfb35u+ICIQDgiFtWFpWwIqi2JMaM/BMP5kstIHist2wPL0Q8Emyi
xA==
-----END CERTIFICATE-----
)";
// For "localhost" and 127.0.0.1
inline const QByteArray kSignedCertificate = R"(-----BEGIN CERTIFICATE-----
MIIBtjCCAVygAwIBAgIUNNR3+lmfUvMM42bXfBY8WjugD7cwCgYIKoZIzj0EAwIw
HDEaMBgGA1UEAwwRRXhhbXBsZSBBdXRob3JpdHkwIBcNMjcwMTAyMTMwMjAyWhgP
MjEyNjEyMDkxMzAyMDJaMBQxEjAQBgNVBAMMCWxvY2FsaG9zdDBZMBMGByqGSM49
AgEGCCqGSM49AwEHA0IABKHjokAPO2+W0M6rjlBoL0WZ173FdO0dK+K5orJ2iis/
s1YrXZnwiJgJ7H+0bXDcBuJIeodNnkP2OecznBxMdhOjgYEwfzAaBgNVHREEEzAR
gglsb2NhbGhvc3SHBH8AAAEwDAYDVR0TAQH/BAIwADATBgNVHSUEDDAKBggrBgEF
BQcDATAdBgNVHQ4EFgQUegIOmVe7kgANMRNNRRgSU/0IGmAwHwYDVR0jBBgwFoAU
0fI4f7YV4oMvao8feKjyQsLXz9EwCgYIKoZIzj0EAwIDSAAwRQIhAKCFMjbm1Mba
5vVKaugo8OWhasOTPdZ30c3IUB7cjkI4AiAaXf4F+8vxXEK2iYwtBJVXZcNEcUqF
JVjviBRvhtNj7w==
-----END CERTIFICATE-----
)";
// Its key
inline const QByteArray kSignedKey = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgillg6pUk0wKBNk3f
FsepTUsIW5W7wMwbbjjrV1/hfgehRANCAASh46JADztvltDOq45QaC9Fmde9xXTt
HSviuaKydoorP7NWK12Z8IiYCex/tG1w3AbiSHqHTZ5D9jnnM5wcTHYT
-----END PRIVATE KEY-----
)";
