package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices;

import com.zeroone.star.project.dto.j5.shipper.ShipperContactDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperInvoiceDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperMailAddressDTO;
import com.zeroone.star.project.dto.j5.shipper.ShipperPaymentWayDTO;
import com.zeroone.star.project.dto.j5.shipper.mzj.ShipperUpdateDTO;
import com.zeroone.star.project.vo.j5.shipper.mzj.*;
import com.zeroone.star.tmsShipper.entity.mzj.*;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.ReportingPolicy;

import java.time.Instant;
import java.time.LocalDateTime;
import java.time.ZoneId;
import java.time.ZonedDateTime;
import java.util.Date;
import java.util.List;

@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface ShipperConvertMapper_mzj {

    /* ======== do->vo ======== */
    /* 联系人 */
    ShipperContactVO contactToVO(TShipperContact source);

    List<ShipperContactVO> contactListToVOList(List<TShipperContact> source);

    /* 开票 */
    ShipperInvoiceVO invoiceToVO(TShipperInvoice source);

    List<ShipperInvoiceVO> invoiceListToVOList(List<TShipperInvoice> source);

    /* 收付款 */
    ShipperPaymentWayVO paymentWayToVO(TShipperPaymentWay source);

    List<ShipperPaymentWayVO> paymentWayListToVOList(List<TShipperPaymentWay> source);

    /* 邮寄 */
    ShipperMailAddressVO mailAddressToVO(TShipperMailAddress source);

    List<ShipperMailAddressVO> mailAddressListToVOList(List<TShipperMailAddress> source);

    /* 主表 */
    @Mapping(target = "createTime", expression = "java(toDate(source.getCreateTime()))")
    @Mapping(target = "updateTime", expression = "java(toDate(source.getUpdateTime()))")
    ShipperDetailVO shipperToDetailVO(TShipper source);

    /* ======== dto->do ======== */

    /* 主表：area 是 List<String>，库里是 varchar，需拼串 */
    TShipper updateDtoToDO(ShipperUpdateDTO source);

    /* 联系人 */
    TShipperContact contactDTOToDO(ShipperContactDTO source);

    List<TShipperContact> contactDTOListToDOList(List<ShipperContactDTO> source);

    /* 开票 */
    TShipperInvoice invoiceDTOToDO(ShipperInvoiceDTO source);

    List<TShipperInvoice> invoiceDTOListToDOList(List<ShipperInvoiceDTO> source);

    /* 收付款 */
    TShipperPaymentWay paymentWayDTOToDO(ShipperPaymentWayDTO source);

    List<TShipperPaymentWay> paymentWayDTOListToDOList(List<ShipperPaymentWayDTO> source);

    /* 邮寄 */
    TShipperMailAddress mailAddressDTOToDO(ShipperMailAddressDTO source);

    List<TShipperMailAddress> mailAddressDTOListToDOList(List<ShipperMailAddressDTO> source);

    /* 日期转换 */
    /**
     * LocalDateTime → Date，MapStruct 遇到类型不兼容会静默跳过，必须显式转换
     * <p>参数 {@code LocalDateTime.of(2026, 11, 21, 10, 0, 0)}
     * <p>返回 {@code Sat Nov 21 10:00:00 CST 2026}
     *
     * @param time 数据库读出的 LocalDateTime，可为 null
     * @return 对应时区的 Date；time 为 null 时返回 null
     */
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