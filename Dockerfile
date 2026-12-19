FROM klee/klee:2.3

RUN sudo sed -i '/kitware/d' /etc/apt/sources.list /etc/apt/sources.list.d/*.list || true
# RUN sudo apt-key adv --keyserver keyserver.ubuntu.com --recv-keys 42D5A192B819C5DA
RUN sudo apt-get update
RUN sudo apt-get install -y \
    openssh-server \
    openssh-client

ENV PATH=/home/klee/klee_build/bin:$PATH
COPY demo demo

RUN sudo service ssh start
EXPOSE 22

ENTRYPOINT ["/bin/bash"]
