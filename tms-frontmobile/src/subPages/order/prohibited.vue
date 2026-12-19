<script setup lang="ts">
definePage({ name: 'goods-prohibited', style: { navigationBarTitleText: '禁限物品运输说明', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
</script>

<template>
  <view class="doc">
    <view>为了切实提升运输安全管理，保障人民生命财产安全，不支持运输下列货物：</view>
    <view>1、现钞、钞票、人民币、钱。</view>
    <view>2、各类武器、弹药、手枪、枪支、子弹、炮弹、手榴弹、地雷、炸弹等。</view>
    <view>3、各类易爆炸性物品。如雷管、炸药、火药、鞭炮等。</view>
    <view>4、各类易燃烧性物品，包括液体、气体和固体。如汽油、煤油、桐油、酒精、生漆、柴油、气雾剂、气体打火机、瓦斯气瓶、磷、硫磺、火柴等。</view>
    <view>5、各类易腐蚀性物品，如火硫酸、盐酸、硝酸、有机溶剂、农药、双氧水、危险化学品等。</view>
    <view>6、各类放射性元素及容器，如钴、钚、钋、镭、、铀等。</view>
    <view>7、各类烈性毒药，如铊、砷、三氧化砷、氧化亚砷、白、灰砷、金属砷、砒霜、氰化物、钾氰化物、钠氰化物、氢氰化物等。</view>
    <view>8、各类麻醉药物，如鸦片（包括罂粟壳、花、苞、叶）、吗啡、可卡因、海洛因、大麻、冰毒、麻黄素及其它制品等。</view>
    <view>9、各类生化制品和传染性物品，如炭疽、危险性病菌、毒气、毒素、医药用废弃物等。</view>
    <view>10、各种危害国家安全和社会政治稳定以及淫秽出版物、宣传片、印刷品。</view>
    <view>11、各种妨害公共卫生的物品，如尸骨、动物器官、肢体、未经硝制的兽皮、未经药制的兽骨等。</view>
    <view>12、国家法律、法规、行政规章明令禁止流通、进出境物品。如国家秘密文件和资料、国家货币及伪造货币和有价证券、仿真武器、濒危野生动物及其仿制品等。</view>
    <view>13、其他国家法律法规禁止运输的，在运输、装卸和贮存保管过程中容易造成人身伤亡和财产损毁而需要特别防护的货物。</view>
    <view>对于国家法律法规禁止以上限制运输的物品，平台作为网络货运人无法进行运输，托运人不应提交相关订单。因托运人故意隐瞒运输货物的性质而造成损失，托运人需要承担一切经济和法律责任。</view>
  </view>
</template>

<style scoped>
.doc{padding:18px;background:white;color:#333;font-size:15px;line-height:1.8}
.doc view{margin-bottom:12px}
</style>
