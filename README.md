# ros2-qos-pipeline

ROS 2 Jazzy 入门实验：在 Mac 上通过 Docker 启动发布者和订阅者，观察 `/chatter` 消息，并查看服务质量（QoS）配置。

当前仓库记录环境搭建与概念验证，尚未实现自定义节点或 QoS 对比测试。

## 操作约定与准备

- `%` 表示在 **Mac 宿主机**执行。
- `#` 表示在 **Docker 容器内**执行，实际提示符类似 `root@ros2-jazzy:/#`。
- **复制命令时不要复制行首的 `%` 或 `#`。** 下方使用 `console` 代码块展示提示符，提示符不是命令的一部分。
- 安装并启动 Docker Desktop，准备三个终端窗口。首次运行会下载 `osrf/ros:jazzy-desktop` 镜像。
- 以下保留实验截图中的 `--network host`。Mac 使用此功能需要 Docker Desktop 4.34 或更新版本，并在 Settings → Resources → Network 中启用 host networking。三个终端进入同一容器的本实验也可以直接去掉 `--network host`，无需宿主机网络模式。[Docker 官方说明](https://docs.docker.com/engine/network/drivers/host/)

通信链路：**终端 1 的 talker → `/chatter` 话题 → 终端 2 的 listener**。终端 3 用于查看节点、消息和 QoS。

## 阶段一：启动环境（Mac，终端 1）

```console
% docker run -it --rm --name ros2-jazzy --hostname ros2-jazzy --network host osrf/ros:jazzy-desktop
```

看到 `root@ros2-jazzy:/#` 后，说明已进入容器。`--name` 方便其他终端找到同一个容器；`--rm` 表示容器停止后自动删除。

## 阶段二：启动发布者（容器，终端 1）

```console
# source /opt/ros/jazzy/setup.bash
# ros2 run demo_nodes_cpp talker
```

预期持续看到 `Publishing: 'Hello World: 1'` 等输出，数字递增。保留这个窗口运行，暂时不要按 `Ctrl+C`。

![终端 1：talker 发布消息](docs/images/talker.png)

## 阶段三：启动订阅者（终端 2）

新开一个 Mac 终端，进入同一容器：

```console
% docker exec -it ros2-jazzy bash
```

进入后加载 ROS 2 环境，再运行 listener。每个通过 `docker exec` 新开的 shell 都要加载环境。

```console
# source /opt/ros/jazzy/setup.bash
# ros2 run demo_nodes_cpp listener
```

预期持续看到 `I heard: [Hello World: ...]`，说明 listener 正在接收消息。保留窗口运行；计数不一定从 1 开始。

![终端 2：listener 接收消息](docs/images/listener.png)

## 阶段四：查看节点、话题与 QoS（终端 3）

再新开一个 Mac 终端：

```console
% docker exec -it ros2-jazzy bash
```

进入容器并加载环境：

```console
# source /opt/ros/jazzy/setup.bash
```

### 1. 查看节点

```console
# ros2 node list
```

预期包含 `/talker` 和 `/listener`。

### 2. 查看话题

```console
# ros2 topic list
```

预期包含 `/chatter`，通常还会看到 `/rosout`、`/parameter_events`。

### 3. 查看原始消息

```console
# ros2 topic echo /chatter
```

预期输出类似以下内容（示例，不是本仓库保存的实测截图）：

```yaml
data: 'Hello World: 100'
---
data: 'Hello World: 101'
---
```

按 **Ctrl+C** 停止 echo，回到容器提示符；不会停止其他终端的 talker 或 listener。

### 4. 查看 QoS 配置

```console
# ros2 topic info /chatter -v
```

QoS（Quality of Service，服务质量）规定消息传输的可靠性、历史缓存、持久性等行为。`-v` 会分别列出发布端和订阅端的信息。

![终端 3：chatter 的发布端、订阅端及 QoS](docs/images/chatter-qos.png)

以上实际截图显示：

| 项目 | 观测结果 |
| --- | --- |
| 消息类型 | `std_msgs/msg/String` |
| 发布端 / 订阅端数量 | 各 1 个 |
| 节点 | `talker` / `listener` |
| Reliability | 两端均为 `RELIABLE` |
| Durability | 两端均为 `VOLATILE` |
| History (Depth) | 两端均显示 `UNKNOWN` |
| Liveliness | 两端均为 `AUTOMATIC` |

`UNKNOWN` 表示本次输出没有给出可判定的历史缓存配置，不能据此推断队列深度。截图证明了示例节点通信及配置查看，尚不能证明不同 QoS 策略下的丢包率、延迟或性能表现。

## 阶段五：结束与清理

1. 终端 3：若 echo 仍在运行，先按 `Ctrl+C`，然后输入 `exit` 退出该 shell。
2. 终端 2：按 `Ctrl+C` 停止 listener，再输入 `exit`。
3. 终端 1：按 `Ctrl+C` 停止 talker，再输入 `exit`，退出启动容器时的主 shell。

容器在**主进程退出**后停止，并由 `--rm` 自动删除，**不是等最后一个 `docker exec` 终端退出才删除**。如果先退出终端 1 的主 shell，其他容器终端也会失去运行环境。镜像仍保留，但容器内未通过挂载保存的修改会丢失。[Docker 官方说明](https://docs.docker.com/reference/cli/docker/container/run/)

可在 Mac 检查容器是否已删除：

```console
% docker ps -a --filter name=ros2-jazzy
```

预期不再出现名为 `ros2-jazzy` 的容器。下次从阶段一重新开始。

## 完成标准

- talker 持续发布，listener 持续接收。
- 节点列表包含 `/talker` 和 `/listener`，话题列表包含 `/chatter`。
- `ros2 topic echo /chatter` 能读取消息。
- `ros2 topic info /chatter -v` 能查看两端 QoS。
- 按清理步骤退出后，临时容器已删除。

本仓库的三张截图来自已有实验，分别记录发布、接收与 QoS 输出；未附 node list、topic list、echo 或清理结果截图。
