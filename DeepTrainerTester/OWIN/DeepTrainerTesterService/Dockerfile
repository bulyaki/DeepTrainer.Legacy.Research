FROM mcr.microsoft.com/dotnet/framework/runtime:4.8-windowsservercore-ltsc2022
WORKDIR C:/app
COPY bin/x64/Release/ ./
ENV DEEPTRAINER_URL=http://+:8080/
EXPOSE 8080
ENTRYPOINT ["DeepTrainerTesterService.exe"]
