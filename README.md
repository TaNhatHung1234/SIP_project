# Tài liệu Luồng Hoạt động Protocol SIP (Session Initiation Protocol)

Tài liệu này giải thích chi tiết quy trình thiết lập, duy trì và kết thúc một cuộc gọi SIP (Session Initiation Protocol) giữa hai máy khách (**Client A** và **Client B**) thông qua một **SIP Server**.

---

## 1. Sơ đồ Luồng Hoạt động (SIP Call Flow Diagram)

### Hình ảnh Minh họa Luồng SIP (Image)
![SIP Call Flow Diagram](https://upload.wikimedia.org/wikipedia/commons/thumb/d/d7/Sip_call_flow.svg/800px-Sip_call_flow.svg.png)

*Hình 1: Sơ đồ tương tác các bản tin SIP giữa các thiết bị và Server.*

---

### Sơ đồ Mermaid (Hỗ trợ hiển thị trực quan trên GitHub/GitLab)

```mermaid
sequenceDiagram
    autonumber
    actor ClientA as Client A
    participant Server as SIP Server
    actor ClientB as Client B

    Note over ClientA, Server: Đăng ký thiết bị
    ClientA->>Server: REGISTER

    Note over ClientA, ClientB: Thiết lập cuộc gọi (Call Setup)
    ClientA->>Server: INVITE
    Server->>ClientB: INVITE
    ClientB-->>Server: 100 Trying
    Server-->>ClientA: 100 Trying
    ClientB-->>Server: 180 Ringing
    Server-->>ClientA: 180 Ringing
    ClientB-->>Server: 200 OK
    Server-->>ClientA: 200 OK
    ClientA->>Server: ACK
    Server->>ClientB: ACK

    Note over ClientA, ClientB: Cuộc gọi thoại (RTP Media Session)

    Note over ClientA, ClientB: Kết thúc cuộc gọi (Call Teardown)
    ClientA->>Server: BYE
    Server->>ClientB: BYE
    ClientB-->>Server: 200 OK
    Server-->>ClientA: 200 OK
```

---

### Sơ đồ Dạng Văn bản (ASCII Diagram)

```text
Client A                  SIP Server                  Client B
   |                          |                          |
   | REGISTER --------------> |                          |
   |                          |                          |
   | INVITE ----------------> | -----------------------> | INVITE
   | 100 Trying <----------- | <----------------------- | 100 Trying
   | 180 Ringing <---------- | <----------------------- | 180 Ringing
   | 200 OK <---------------- | <----------------------- | 200 OK
   | ACK -------------------> | -----------------------> | ACK
   |                          |                          |
   | =========== Voice Session Established ============= |
   |                          |                          |
   | BYE -------------------> | -----------------------> | BYE
   | 200 OK <---------------- | <----------------------- | 200 OK
```

---

## 2. Giải thích Chi tiết Các Bước trong Luồng Call Flow

### Giai đoạn 1: Đăng ký thiết bị (Registration)
1. **`REGISTER`**: Client A gửi yêu cầu đăng ký địa chỉ IP/URI của mình lên SIP Registrar Server để hệ thống biết định danh và vị trí định tuyến của thiết bị.

### Giai đoạn 2: Khởi tạo cuộc gọi (Call Setup)
2. **`INVITE`**: Client A gửi thông điệp `INVITE` đến SIP Server để khởi tạo cuộc gọi đến Client B (thường chứa mô tả thông số truyền thông SDP - Session Description Protocol).
3. **`INVITE` (Server -> Client B)**: SIP Server tìm kiếm vị trí của Client B và chuyển tiếp yêu cầu `INVITE`.
4. **`100 Trying`**: SIP Server / Client B gửi thông điệp phản hồi provisional (1xx) thông báo rằng yêu cầu đang được xử lý.
5. **`180 Ringing`**: Client B đổ chuông và gửi tín hiệu báo chuông quay lại cho SIP Server, sau đó SIP Server chuyển tiếp về Client A.
6. **`200 OK`**: Client B nhấc máy (chấp nhận cuộc gọi). Phản hồi `200 OK` chứa SDP của Client B được truyền ngược lại về Client A.
7. **`ACK`**: Client A gửi xác nhận `ACK` đã nhận phản hồi `200 OK`, hoàn tất cái bắt tay 3 bước (3-way handshake).

### Giai đoạn 3: Truyền nhận dữ liệu thoại (Media Session)
8. **`Voice Session Established`**: Dữ liệu âm thanh/video được truyền trực tiếp giữa Client A và Client B (thường qua giao thức **RTP/RTCP**), không nhất thiết phải đi qua SIP Server.

### Giai đoạn 4: Kết thúc cuộc gọi (Call Teardown)
9. **`BYE`**: Một trong hai bên (ở đây là Client A) gác máy và gửi yêu cầu `BYE` để ngắt kết nối.
10. **`200 OK`**: Client B xác nhận đã nhận thông điệp `BYE` và giải phóng tài nguyên cuộc gọi.

---

## 3. Mã trạng thái SIP (SIP Response Codes) phổ biến

| Mã trạng thái | Tên trạng thái | Loại phản hồi | Mô tả |
| :--- | :--- | :--- | :--- |
| **100** | Trying | Informational (1xx) | Yêu cầu đang được xử lý |
| **180** | Ringing | Informational (1xx) | Thiết bị nhận đang đổ chuông |
| **200** | OK | Success (2xx) | Yêu cầu thành công |
| **401 / 407** | Unauthorized | Client Error (4xx) | Đòi hỏi xác thực người dùng |
| **486** | Busy Here | Client Error (4xx) | Máy bận |
| **603** | Decline | Global Failure (6xx) | Từ chối cuộc gọi |

---

## 4. Tài liệu tham khảo
- **RFC 3261**: SIP: Session Initiation Protocol
- **RFC 3550**: RTP: A Transport Protocol for Real-Time Applications
