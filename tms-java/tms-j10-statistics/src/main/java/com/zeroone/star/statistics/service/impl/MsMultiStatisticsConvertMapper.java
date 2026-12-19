package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.vo.j10.customer.CustomerDailyExportVO;
import com.zeroone.star.project.vo.j10.customer.CustomerDailyVO;
import com.zeroone.star.project.vo.j10.customer.WaitReceiveOrderAmountExportVO;
import com.zeroone.star.project.vo.j10.customer.WaitReceiveOrderAmountVO;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountExportVO;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountVO;
import com.zeroone.star.project.vo.j10.operation.OilCardRateExportVO;
import com.zeroone.star.project.vo.j10.operation.OilCardRateVO;
import com.zeroone.star.project.vo.j10.operation.VehicleWaybillStatisticsExportVO;
import com.zeroone.star.project.vo.j10.operation.VehicleWaybillStatisticsVO;
import com.zeroone.star.statistics.convert.MsPropertyConvert;
import com.zeroone.star.statistics.result.WaitReceiveOrderResult;
import org.mapstruct.AfterMapping;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.MappingTarget;

import java.util.List;

/**
 * MapStruct转换器
 */
@Mapper(componentModel = "spring", imports = MsPropertyConvert.class)
public interface MsMultiStatisticsConvertMapper {

    WaitReceiveOrderAmountVO toWaitReceiveOrderAmountVO(WaitReceiveOrderResult result);

    /**
     * 外调油卡车比例VO转换
     */
    @Mapping(target = "oilCardRate", expression = "java(MsPropertyConvert.rateConvert(source.getOilCardRate()))")
    OilCardRateExportVO toExportVO(OilCardRateVO source);

    /**
     * 车辆运单VO转换
     * @param source
     * @return
     */
    @Mapping(target = "driverNameList", expression = "java(MsPropertyConvert.joinNames(source.getDriverNameList()))")
    VehicleWaybillStatisticsExportVO toExportVO(VehicleWaybillStatisticsVO source);

    /**
     * 客户应收VO转换
     * @param source
     * @return
     */
    WaitReceiveOrderAmountExportVO toExportVO(WaitReceiveOrderAmountVO source);

    /**
     * 客服月每日运单VO转换
     * @param source
     * @return
     */
    CustomerWaybillCountExportVO toExportVO(CustomerWaybillCountVO source);

    /**
     * 客户日报VO转换
     * @param source
     * @return
     */
    @Mapping(target = "rate", expression = "java(MsPropertyConvert.rateConvert(source.getRate()))")
    CustomerDailyExportVO toExportVO(CustomerDailyVO source);


    /**
     * 把 waybillCount 列表摊到 day1 ~ day31，缺的补 0
     */
    @AfterMapping
    default void fillDayColumns(CustomerWaybillCountVO source,
                                @MappingTarget CustomerWaybillCountExportVO target) {
        List<Integer> counts = source.getWaybillCount();

        target.setDay1(MsPropertyConvert.dayValue(counts, 0));
        target.setDay2(MsPropertyConvert.dayValue(counts, 1));
        target.setDay3(MsPropertyConvert.dayValue(counts, 2));
        target.setDay4(MsPropertyConvert.dayValue(counts, 3));
        target.setDay5(MsPropertyConvert.dayValue(counts, 4));
        target.setDay6(MsPropertyConvert.dayValue(counts, 5));
        target.setDay7(MsPropertyConvert.dayValue(counts, 6));
        target.setDay8(MsPropertyConvert.dayValue(counts, 7));
        target.setDay9(MsPropertyConvert.dayValue(counts, 8));
        target.setDay10(MsPropertyConvert.dayValue(counts, 9));
        target.setDay11(MsPropertyConvert.dayValue(counts, 10));
        target.setDay12(MsPropertyConvert.dayValue(counts, 11));
        target.setDay13(MsPropertyConvert.dayValue(counts, 12));
        target.setDay14(MsPropertyConvert.dayValue(counts, 13));
        target.setDay15(MsPropertyConvert.dayValue(counts, 14));
        target.setDay16(MsPropertyConvert.dayValue(counts, 15));
        target.setDay17(MsPropertyConvert.dayValue(counts, 16));
        target.setDay18(MsPropertyConvert.dayValue(counts, 17));
        target.setDay19(MsPropertyConvert.dayValue(counts, 18));
        target.setDay20(MsPropertyConvert.dayValue(counts, 19));
        target.setDay21(MsPropertyConvert.dayValue(counts, 20));
        target.setDay22(MsPropertyConvert.dayValue(counts, 21));
        target.setDay23(MsPropertyConvert.dayValue(counts, 22));
        target.setDay24(MsPropertyConvert.dayValue(counts, 23));
        target.setDay25(MsPropertyConvert.dayValue(counts, 24));
        target.setDay26(MsPropertyConvert.dayValue(counts, 25));
        target.setDay27(MsPropertyConvert.dayValue(counts, 26));
        target.setDay28(MsPropertyConvert.dayValue(counts, 27));
        target.setDay29(MsPropertyConvert.dayValue(counts, 28));
        target.setDay30(MsPropertyConvert.dayValue(counts, 29));
        target.setDay31(MsPropertyConvert.dayValue(counts, 30));
    }
}