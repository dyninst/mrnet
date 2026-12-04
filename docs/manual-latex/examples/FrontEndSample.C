front_end_main(...) {
    Network * net;
    Communicator * comm;
    Stream * stream;
    PacketPtr packet;
    int tag = FirstApplicationTag;
    float result;

    net = Network::CreateNetworkFE(topology_file, backend_exe, argv);
    comm = net->get_BroadcastCommunicator( );
    stream = net->new_Stream(comm, TFILTER_SUM, SFILTER_WAITFORALL);
    stream->send(tag, "%d", SUM_INIT);
    stream->recv(&tag, packet);
    packet->unpack("%f", &result);
}
