FROM ubuntu
RUN apt update -q && \
  apt install -y -q gcc && \
  apt install -y -q vim
RUN /bin/bash

