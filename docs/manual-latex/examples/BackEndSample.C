back_end_main(int argc, char** argv) {
    Stream * stream;
    PacketPtr packet;
    int val, tag;
    float random_float = (float) random( );

    Network * net = Network::CreateNetworkBE(argc,argv);
    net->recv(&tag, packet, &stream);
    packet->unpack("%d", &val );
    if( val == SUM_INIT )
        stream->send(tag, "%f", random_float);
}
