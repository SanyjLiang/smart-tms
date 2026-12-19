package com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j5.shipper.zzh.EmployeeNameDTO;
import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperLatestTrackDTO;
import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperOrderCountDTO;
import com.zeroone.star.project.query.j5.shipper.zzh.ShipperListQuery;
import com.zeroone.star.project.vo.j5.shipper.zzh.ShipperListVO;
import com.zeroone.star.tmsShipper.entity.zzh.ZzhUserHolder;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperContact;
import com.zeroone.star.tmsShipper.entity.zzh.ShipperType;
import com.zeroone.star.tmsShipper.entity.zzh.TShipper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperContactMapper_zzh;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperQueryMapper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.ShipperTypeMapper;
import com.zeroone.star.tmsShipper.mapper.zzhMapper.TShipperMapper_zzh;
import com.zeroone.star.tmsShipper.service.BaseShipperMessageServices.GetShipperListService;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.util.StringUtils;

import java.time.ZoneId;
import java.util.*;

@Service
@RequiredArgsConstructor
public class GetShipperListServiceImpl implements GetShipperListService {

    private final TShipperMapper_zzh shipperMapper;
    private final ShipperContactMapper_zzh shipperContactMapperZzh;
    private final ShipperTypeMapper shipperTypeMapper;
    private final ShipperQueryMapper shipperQueryMapper;
    private final ZzhUserHolder zzhUserHolder;

    @Override
    public PageDTO<ShipperListVO> getShipperList(ShipperListQuery condition) {
        Long enterpriseId = requireEnterpriseId();
        LambdaQueryWrapper<TShipper> wrapper = buildWrapper(condition, enterpriseId);
        // PageQuery 的 pageIndex/pageSize 是 long 基本类型，不传时为 0 → MP 会按 0 处理导致查不到数据。
        // 默认「15条/页」、上限 100,页码至少 1、每页默认 15、最多 100。
        long pageIndex = Math.max(1, condition.getPageIndex());
        long rawSize = condition.getPageSize();
        long pageSize = Math.min(100, rawSize <= 0 ? 15 : rawSize);
        Page<TShipper> page = new Page<>(pageIndex, pageSize);
        shipperMapper.selectPage(page, wrapper);

        PageDTO<ShipperListVO> result = new PageDTO<>();
        result.setPageIndex(page.getCurrent());
        result.setPageSize(page.getSize());
        result.setTotal(page.getTotal());
        result.setPages(page.getPages());
        result.setRows(buildRows(page.getRecords(), enterpriseId));
        return result;
    }

    private LambdaQueryWrapper<TShipper> buildWrapper(ShipperListQuery condition, Long enterpriseId) {
        LambdaQueryWrapper<TShipper> wrapper = new LambdaQueryWrapper<>();
        wrapper.select(TShipper::getShipperId,
                        TShipper::getShortName,
                        TShipper::getConsignor,
                        TShipper::getArea,
                        TShipper::getShipperNature,
                        TShipper::getVerifyFlag,
                        TShipper::getTagType,
                        TShipper::getGrade,
                        TShipper::getTaxPoint,
                        TShipper::getManagerId,
                        TShipper::getCustomerServiceId,
                        TShipper::getAuditStatus,
                        TShipper::getCreateUserName,
                        TShipper::getCreateTime)
                .eq(TShipper::getEnterpriseId, enterpriseId)
                .like(StringUtils.hasText(condition.getShortName()), TShipper::getShortName, condition.getShortName())
                .like(StringUtils.hasText(condition.getConsignor()), TShipper::getConsignor, condition.getConsignor())
                .eq(StringUtils.hasText(condition.getArea()), TShipper::getArea, condition.getArea())
                .eq(condition.getShipperNature() != null, TShipper::getShipperNature, condition.getShipperNature())
                .eq(condition.getVerifyFlag() != null, TShipper::getVerifyFlag, condition.getVerifyFlag())
                .eq(condition.getTagType() != null, TShipper::getTagType, condition.getTagType())
                .eq(condition.getGrade() != null, TShipper::getGrade, condition.getGrade())
                .eq(condition.getTaxPoint() != null, TShipper::getTaxPoint, condition.getTaxPoint())
                .eq(condition.getManagerId() != null, TShipper::getManagerId, condition.getManagerId())
                .eq(condition.getCustomerServiceId() != null, TShipper::getCustomerServiceId, condition.getCustomerServiceId())
                .eq(condition.getAuditStatus() != null, TShipper::getAuditStatus, condition.getAuditStatus())
                .like(StringUtils.hasText(condition.getCreateUserName()), TShipper::getCreateUserName, condition.getCreateUserName());

        if (Boolean.TRUE.equals(condition.getOnlyNoManager())) {
            wrapper.isNull(TShipper::getManagerId);
        }
        if (StringUtils.hasText(condition.getKeyword())) {
            String keyword = condition.getKeyword().trim();
            wrapper.and(query -> query
                    .like(TShipper::getConsignor, keyword)
                    .or()
                    .like(TShipper::getShortName, keyword)
                    .or()
                    .like(TShipper::getCreateUserName, keyword));
        }
        if (condition.getShipperType() != null) {
            wrapper.apply("EXISTS (SELECT 1 FROM t_shipper_type st " +
                    "WHERE st.shipper_id = t_shipper.shipper_id AND st.shipper_type = {0})", condition.getShipperType());
        }
        wrapper.orderByDesc(TShipper::getCreateTime)
                .orderByDesc(TShipper::getShipperId);
        return wrapper;
    }

    private List<ShipperListVO> buildRows(List<TShipper> records, Long enterpriseId) {
        if (records.isEmpty()) {
            return new ArrayList<>();
        }
        List<Long> shipperIds = records.stream().map(TShipper::getShipperId).toList();
        Map<Long, String> contactPhones = loadContactPhones(shipperIds);
        Map<Long, Long> orderCounts = loadOrderCounts(shipperIds, enterpriseId);
        Map<Long, ShipperLatestTrackDTO> latestTracks =
                loadLatestTracks(shipperIds);
        Map<Long, Integer> shipperTypes = loadShipperTypes(shipperIds);

        Set<Long> employeeIds = new LinkedHashSet<>();
        for (TShipper shipper : records) {
            if (shipper.getManagerId() != null) {
                employeeIds.add(shipper.getManagerId());
            }
            if (shipper.getCustomerServiceId() != null) {
                employeeIds.add(shipper.getCustomerServiceId());
            }
        }
        Map<Long, String> employeeNames = loadEmployeeNames(employeeIds);

        List<ShipperListVO> rows = new ArrayList<>(records.size());
        for (TShipper shipper : records) {
            ShipperListVO vo = new ShipperListVO();
            vo.setShipperId(shipper.getShipperId());
            vo.setShortName(shipper.getShortName());
            vo.setConsignor(shipper.getConsignor());
            vo.setContactPhone(contactPhones.get(shipper.getShipperId()));
            // Map<Long,Long> 的值是 SQL COUNT 返回的 Long，VO 是 Integer，显式收窄
            vo.setOrderCount(orderCounts.getOrDefault(shipper.getShipperId(), 0L).intValue());
            vo.setArea(shipper.getArea());
            vo.setShipperNature(shipper.getShipperNature() == null ? null : shipper.getShipperNature().intValue());
            vo.setVerifyFlag(shipper.getVerifyFlag() == null ? null : shipper.getVerifyFlag().intValue());
            vo.setTagType(shipper.getTagType() == null ? null : shipper.getTagType().intValue());
            vo.setGrade(shipper.getGrade() == null ? null : shipper.getGrade().intValue());
            vo.setShipperType(shipperTypes.get(shipper.getShipperId()));
            vo.setTaxPoint(shipper.getTaxPoint());
            vo.setManagerName(employeeNames.get(shipper.getManagerId()));
            vo.setCustomerServiceName(employeeNames.get(shipper.getCustomerServiceId()));
            vo.setAuditStatus(shipper.getAuditStatus());
            vo.setCreateUserName(shipper.getCreateUserName());
            if (shipper.getCreateTime() != null) {
                vo.setCreateTime(Date.from(shipper.getCreateTime().atZone(ZoneId.systemDefault()).toInstant()));
            }
            ShipperLatestTrackDTO track =
                    latestTracks.get(shipper.getShipperId());
            if (track != null) {
                vo.setTrackContent(track.getTrackContent());
                if (track.getTrackTime() != null) {
                    vo.setTrackTime(Date.from(track.getTrackTime().atZone(ZoneId.systemDefault()).toInstant()));
                }
            }
            rows.add(vo);
        }
        return rows;
    }

    private Map<Long, String> loadContactPhones(List<Long> shipperIds) {
        List<ShipperContact> contacts = shipperContactMapperZzh.selectList(new LambdaQueryWrapper<ShipperContact>()
                .select(ShipperContact::getShipperId,
                        ShipperContact::getContactPhone,
                        ShipperContact::getDefaultFlag,
                        ShipperContact::getContactId)
                .in(ShipperContact::getShipperId, shipperIds)
                .orderByAsc(ShipperContact::getContactId));
        Map<Long, String> result = new LinkedHashMap<>();
        for (ShipperContact contact : contacts) {
            result.putIfAbsent(contact.getShipperId(), contact.getContactPhone());
        }
        return result;
    }

    private Map<Long, Long> loadOrderCounts(List<Long> shipperIds, Long enterpriseId) {
        List<ShipperOrderCountDTO> orderCounts =
                shipperQueryMapper.countOrdersByShipperIds(enterpriseId, shipperIds);
        Map<Long, Long> result = new LinkedHashMap<>();
        for (ShipperOrderCountDTO orderCount : orderCounts) {
            result.put(orderCount.getShipperId(), orderCount.getOrderCount());
        }
        return result;
    }

    private Map<Long, ShipperLatestTrackDTO> loadLatestTracks(List<Long> shipperIds) {
        List<ShipperLatestTrackDTO> tracks =
                shipperQueryMapper.findLatestTracksByShipperIds(shipperIds);
        Map<Long, ShipperLatestTrackDTO> result = new LinkedHashMap<>();
        for (ShipperLatestTrackDTO track : tracks) {
            result.put(track.getShipperId(), track);
        }
        return result;
    }

    private Map<Long, Integer> loadShipperTypes(List<Long> shipperIds) {
        List<ShipperType> types = shipperTypeMapper.selectList(new LambdaQueryWrapper<ShipperType>()
                .select(ShipperType::getShipperId, ShipperType::getShipperType, ShipperType::getTypeId)
                .in(ShipperType::getShipperId, shipperIds)
                .orderByAsc(ShipperType::getTypeId));
        Map<Long, Integer> result = new LinkedHashMap<>();
        for (ShipperType type : types) {
            result.putIfAbsent(type.getShipperId(), type.getShipperType());
        }
        return result;
    }

    private Map<Long, String> loadEmployeeNames(Set<Long> employeeIds) {
        Map<Long, String> result = new LinkedHashMap<>();
        if (employeeIds.isEmpty()) {
            return result;
        }
        List<EmployeeNameDTO> employees =
                shipperQueryMapper.findEmployeeNamesByIds(employeeIds);
        for (EmployeeNameDTO employee : employees) {
            result.put(employee.getEmployeeId(), employee.getActualName());
        }
        return result;
    }

    private Long requireEnterpriseId() {
        return zzhUserHolder.getEnterpriseId();
    }
}
