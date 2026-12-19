package com.zeroone.star.tmsap.service.OilApplyServices;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.UpdateWrapper;
import com.zeroone.star.project.dto.j5.shipper.ggk.oilcardoutDTO;
import com.zeroone.star.project.j5.ap.OilApplyApis.OilCardOutApi;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsap.entity.ggk.tPayOrder;
import com.zeroone.star.tmsap.mapper.ggkmapper.OilCardOutMapper;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;
@Service
public class OilCardOutService implements OilCardOutApi {
   @Resource
    OilCardOutMapper oilCardOutMapper;
    @Override
    public JsonVO<String> oilcardoutapi(oilcardoutDTO oilcard) {
        String id=oilcard.getPayOrderNumber();
        QueryWrapper<tPayOrder>qw=new QueryWrapper<>();
        qw.eq("pay_order_number",id);
        tPayOrder state= oilCardOutMapper.selectOne(qw);
        if(state.getPayOrderId()=="")return JsonVO.fail("已经作废，不能重复作废");
        UpdateWrapper<tPayOrder> uw=new UpdateWrapper<>();
        uw.eq("pay_order_number",id).set("pay_order_status",1);
        oilCardOutMapper.update(uw);
        return JsonVO.success("作废成功");
    }
}
