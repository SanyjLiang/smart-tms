package com.zeroone.star.project.dto.j5.shipper.zzh;

import lombok.Data;

import java.time.LocalDateTime;

@Data
public class ShipperLatestTrackDTO {
    private Long shipperId;
    private String trackContent;
    private LocalDateTime trackTime;
}
