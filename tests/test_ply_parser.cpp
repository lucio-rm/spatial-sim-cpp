/*


Paso 5 — Tests en tests/test_ply_parser.cpp y prueba real en src/main.cpp

En tests/test_ply_parser.cpp, escribí 4 TEST(PlyParserTest, ...) usando std::string(TEST_FIXTURES_DIR) + "/valid_10pts.ply" (y lo mismo para empty.ply, corrupt.ply y "no_existe.ply"). En el válido chequeá cloud.size() == 10 y 3 coordenadas exactas con EXPECT_FLOAT_EQ.
En src/main.cpp, llamá a spatial::load_ply_ascii("data/raw/bun_zipper.ply") midiendo con std::chrono::steady_clock cuántos milisegundos tarda e imprimí la cantidad de puntos (debe dar 35947).
Corré make debug y make release, y probá ./build/release/spatial_sim.

Cuando escribas src/ply_parser.cpp (o si te trabás en algo), pasamelo y lo auditamos antes de mergear a main.
*/