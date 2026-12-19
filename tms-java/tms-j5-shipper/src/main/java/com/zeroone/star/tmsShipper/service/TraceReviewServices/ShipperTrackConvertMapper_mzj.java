package com.zeroone.star.tmsShipper.service.TraceReviewServices;

import com.zeroone.star.project.vo.j5.shipper.mzj.ShipperTrackVO;
import com.zeroone.star.tmsShipper.entity.mzj.TShipperTrack;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.ReportingPolicy;

import java.time.Instant;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.time.ZonedDateTime;
import java.util.Date;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface ShipperTrackConvertMapper_mzj {

    /**
     * 跟进记录 DO → VO
     * <p>入参 TShipperTrack(trackId=3, employeeName="智运", trackTime=2026-11-11T23:45:34)
     * <p>返回 ShipperTrackVO(trackId=3, employeeName="智运", trackTime=Wed Nov 11 23:45:34 CST 2026)
     *
     * @param source 数据库查出的跟进记录
     * @return 跟进记录详情 VO
     */
    @Mapping(target = "trackTime", expression = "java(toDate(source.getTrackTime()))")
    @Mapping(target = "nextTrackTime", expression = "java(toDate(source.getNextTrackTime()))")
    @Mapping(target = "createTime", expression = "java(toDate(source.getCreateTime()))")
    ShipperTrackVO trackToVO(TShipperTrack source);

    default Date toDate(LocalDateTime time){
        if(time == null){
            return null;
        }
        ZoneId zoneId = ZoneId.systemDefault(); // 获取系统默认时区
        ZonedDateTime zonedDateTime = time.atZone(zoneId);  // 将LocalDateTime转换为带时区的ZonedDateTime
        Instant instant = zonedDateTime.toInstant();
        return Date.from(instant);
    }
}
