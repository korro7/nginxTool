upstream backend_pool {
    least_conn;
    server 127.0.0.1:8080 weight=1 max_fails=1 fail_timeout=10s;
}
