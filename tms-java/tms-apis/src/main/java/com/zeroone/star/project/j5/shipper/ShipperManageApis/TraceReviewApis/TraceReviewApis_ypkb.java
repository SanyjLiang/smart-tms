package com.zeroone.star.project.j5.shipper.ShipperManageApis.TraceReviewApis;

import com.zeroone.star.project.dto.j5.shipper.ypkb.NewAddressAddDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.shipper.ypkb.MailAddressVO;
import org.springframework.web.bind.annotation.RequestBody;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.RequestParam;

import java.util.List;

public interface TraceReviewApis_ypkb {
    /**
     * 添加邮寄地址
     * @param dto 新地址信息
     * @return 新增结果
     */
    JsonVO<String> add(@Valid @RequestBody NewAddressAddDTO dto);

    /**
     * 查询邮寄信息列表
     * @param shipperId
     * @return 邮寄信息列表
     */
    JsonVO<List<MailAddressVO>> queryList(
            @RequestParam(value = "shipperId", required = true) Long shipperId);
}
